// #include <iostream>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdio.h>
#include <thread>
#include "vosk_api.h"
#include "miniaudio.h"

int process_result(const char*);

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
	ma_pcm_rb *rb = (ma_pcm_rb*)pDevice->pUserData;
	ma_uint32 frames = frameCount;
	void *pBuf;

	// reading data from pInput & storing it in pBuf
	ma_result rbAqcRes = ma_pcm_rb_acquire_write(rb, &frames, &pBuf);
	if (rbAqcRes != MA_SUCCESS) {
		std::cout << "[CALLBACK] Failed to aqcuire write. rbAqcRes = "
			  << rbAqcRes << std::endl;
		return;
	}
	memcpy(pBuf, pInput, frames * sizeof(int16_t));
	ma_result rbComRes = ma_pcm_rb_commit_write(rb, frames);
	if (rbComRes != MA_SUCCESS) {
		std::cout << "[CALLBACK] Failed to commit write. rbComRes = "
			  << rbComRes << std::endl;
		return;
	}
}

int main(int argc, char** argv)
{
	std::cout << "Starting...\n";
	VoskModel *model = vosk_model_new("../models/vosk-model-small-ru-0.22");
	VoskRecognizer *recogniser = vosk_recognizer_new(model, 16000);
	if (model == NULL) {
		printf("Model not found\n");
		return -1;
	}

	// making configuration
	ma_device_config config = ma_device_config_init(ma_device_type_capture);
	config.capture.format = ma_format_s16;
	config.capture.channels = 1;
	config.sampleRate = 16000;
	config.dataCallback = data_callback;

	// creating ring buffer for audio data
	ma_pcm_rb rb;
	const unsigned int SECONDS = 5;
	ma_pcm_rb_init(ma_format_s16,
		       1,
		       16000 * SECONDS,
		       NULL,
		       NULL,
		       &rb);
	config.pUserData = &rb;

	// initialising capture device
	ma_device device;
	if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
		std::cout << "Unable to initialise device\n";
		return -1;
	}
	else {
		std::cout << "Device initialized successfully\n";
	}

	ma_device_start(&device);

	bool isRunning = true;
	while (isRunning) {
		ma_uint32 frames = 1600;
		void *pBuf;

		ma_result rbAqcReadRes = ma_pcm_rb_acquire_read(&rb, &frames, &pBuf);
		if (rbAqcReadRes != MA_SUCCESS) {
			std::cout << "[while] Failed to aqcuire read. rbAqcReadRes = "
				<< rbAqcReadRes << std::endl;
			return rbAqcReadRes;
		}
		if (frames > 0) {
			if(vosk_recognizer_accept_waveform_s(recogniser, (const short*)pBuf, frames))
				process_result(vosk_recognizer_result(recogniser));

			ma_pcm_rb_commit_read(&rb, frames);
		}
		else std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	ma_device_uninit(&device);
	ma_pcm_rb_uninit(&rb);

	vosk_recognizer_free(recogniser);
	vosk_model_free(model);

	return 0;
}

int process_result(const char *result)
{
	std::cout << result << std::endl;
	return 0;
}
