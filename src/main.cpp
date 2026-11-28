// #include <iostream>
#include <stdio.h>
#include "vosk_api.h"

int main(int argc, char** argv)
{
	VoskModel *model = vosk_model_new("../models/vosk-model-small-ru-0.22");
	if (model == NULL) {
		printf("Model not found\n");
		return -1;
	}
	return 0;
}
