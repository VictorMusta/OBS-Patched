#include <obs-module.h>

#include "obs-nvenc.h"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-nvenc", "en-US")

#include <util/threading.h>

MODULE_EXPORT const char *obs_module_description(void)
{
	return "NVIDIA Encoder (NVENC) Plugin";
}

static pthread_t init_thread;
static bool init_thread_started = false;

static void *init_thread_func(void *param)
{
	UNUSED_PARAMETER(param);

	if (!nvenc_supported()) {
		blog(LOG_INFO, "NVENC not supported");
		return NULL;
	}

	obs_nvenc_load();
	obs_cuda_load();

	return NULL;
}

bool obs_module_load(void)
{
	int ret = pthread_create(&init_thread, NULL, init_thread_func, NULL);
	if (ret != 0) {
		blog(LOG_ERROR, "Failed to create initialization thread");
		return false;
	}
	init_thread_started = true;

	return true;
}

void obs_module_unload(void)
{
	if (init_thread_started) {
		pthread_join(init_thread, NULL);
		init_thread_started = false;
	}

	obs_cuda_unload();
	obs_nvenc_unload();
}
