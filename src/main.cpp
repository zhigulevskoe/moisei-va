// #include <iostream>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdio.h>
#include <thread>

#include "vosk_api.h"
#include "miniaudio.h"
#include "TinyJSON.h"

using namespace TinyJSON;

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

	// launching Vosk
	VoskModel *model = vosk_model_new("../models/vosk-model-small-ru-0.22");
	VoskRecognizer *recogniser = vosk_recognizer_new(model, 16000);
	if (model == NULL) {
		printf("Model not found\n");
		return -1;
	}

	// making miniaudio configuration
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
	} else std::cout << "Device initialized successfully\n";

	ma_device_start(&device);

	// main cycle:
	// 1. capture an audio
	// 2. feed that shit to Vosk
	// 3. process Vosk's JSON answer (external function)
	int isRunning = 3;
	while (isRunning) {
		ma_uint32 frames = 1600;
		void *pBuf;

		ma_result rbAqcReadRes = ma_pcm_rb_acquire_read(&rb, &frames, &pBuf);
		if (rbAqcReadRes != MA_SUCCESS) {
			std::cout << "[while] Failed to aqcuire read. rbAqcReadRes = "
				<< rbAqcReadRes << std::endl;
			return rbAqcReadRes;
		} // if
		if (frames > 0) {
			int shitass = 11037;
			if(vosk_recognizer_accept_waveform_s(recogniser, (const short*)pBuf, frames)) {
				isRunning = process_result(vosk_recognizer_result(recogniser));
				// std::cout << "shitass: " << shitass << std::endl;
			}
			ma_pcm_rb_commit_read(&rb, frames);
		} // if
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
	// std::cout << "Entr processing func\n";
	// DEBUG TEMP SHIT
	// std::cout << result << std::endl;
	
	// parsing JSON string
	// fuck whoever wrote this fiece of shitass library
	parse_options options = {};
	options.throw_exception = true;
	auto json = TinyJSON::TJ::parse(result, options);
	auto tjjson = dynamic_cast<TJValueObject*>(json);
	auto str = tjjson->try_get_string("text");
	if (str == nullptr) {
		std::cout << "str == nullptr\n";
		return 0;
	}
	std::cout << "\"" << str << "\" were said\n";

	if (strcmp(str, "убейся") == 0) {
		std::cout << "ok, killing myself\n";
		return 0;
	}
	return 1;
}
