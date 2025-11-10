#include <stdio.h>
#include <unistd.h>

#include <AL/al.h>
#include <AL/alc.h>
#include <stdlib.h>


#include "audio_data.h"

void check_error(const char *error_msg) {
	ALenum error = alGetError();
	if (error != AL_NO_ERROR) {
		fprintf(stderr, "Error: %s\n", error_msg);
		exit(EXIT_FAILURE);
	}
}

void ccheck_error(ALCdevice *dev, const char *error_msg) {
	ALCenum error = alcGetError(dev);
	if (error != AL_NO_ERROR) {
		fprintf(stderr, "Error: %s\n", error_msg);
		exit(EXIT_FAILURE);
	}
}

int main(void) {
	printf("Hello, World!\n");
	ALCdevice *device = NULL;
	ALCcontext *context = NULL;
	ALuint source;
	ALuint buffer;

	device = alcOpenDevice(NULL);
	if(!device) {
		fprintf(stderr, "Failed to open default device!\n");
		return EXIT_FAILURE;
	}

	alcGetError(device);

	context = alcCreateContext(device, NULL);
	if (context == NULL) {
		exit(EXIT_FAILURE);
	}
	ccheck_error(device, "Unable to create context");

	alcMakeContextCurrent(context);
	ccheck_error(device, "failed to make context current");

	ALfloat listenerOri[] = {0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f};
	alListener3f(AL_POSITION, 0, 0, 1.0f);
	check_error("unable to set listener position");
	alListener3f(AL_VELOCITY, 0, 0, 0);
	check_error("unable to set listener velocity");
	alListenerfv(AL_ORIENTATION, listenerOri);
	check_error("unable to set listener orientation");

	alGenSources(1, &source);
	check_error("unable to create source");

	alSourcef(source, AL_PITCH, 1);
	check_error("unable to set source pitch");
	alSourcef(source, AL_GAIN, 1);
	check_error("unable to set source gain");

	alSource3f(source, AL_POSITION, 0, 0, 0);
	check_error("unable to set source position");
	alSource3f(source, AL_VELOCITY, 0, 0, 0);
	check_error("unable to set source position");
	alSourcei(source, AL_LOOPING, AL_FALSE);
	check_error("unable to set looping");

	alGenBuffers(1, &buffer);
	check_error("unable to create buffer");

	alBufferData(buffer, AL_FORMAT_MONO16, data, sizeof(data), 48000);
	check_error("unable to set buffer data");
	alSourcei(source, AL_BUFFER, buffer);
	check_error("unable to set source buffer");

	alSourcePlay(source);

	int state = 1;


	alGetSourcei(source, AL_SOURCE_STATE,&state);
	check_error("unable to get source state");
	while (state != AL_STOPPED) {
		alGetSourcei(source, AL_SOURCE_STATE,&state);
		check_error("unable to get source state");
	}

	printf("Exiting\n");
    return 0;
}
