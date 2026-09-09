/* Alsa Capture */

#include <alsa/asoundlib.h>
#include <stdio.h>
#include <signal.h>

#define INPUT_DEVICE "hw:2,0"
#define OUTPUT_DEVICE "hw:1,0"

#define RATE 48000
#define PERIOD_FRAMES 1024

/* Audio Stats */

int overruns = 0;

/* Plug your actual filter here - identity passthrough for now */

static void filter_init(void)
{
	fprintf(stderr, "filter init: passthru\n");
}

static void process_period(void *)
{
}

static float process_sample(float x)
{
	/* replace with fir_lowpass_process(x), cw_filter_process(x), etc. */
	return x;   
}

static snd_pcm_t *open_pcm(const char *device, snd_pcm_stream_t stream, unsigned int rate)
{
	int rc;
	snd_pcm_t *handle = NULL;
	snd_pcm_hw_params_t *params;
 
	rc = snd_pcm_open(&handle, device, stream, 0);

	if (rc < 0) {
        
		fprintf(stderr, "open %s (%s): %s\n", device, stream == SND_PCM_STREAM_CAPTURE ? "capture" : "playback",
                snd_strerror(rc));
		return NULL;
	}
		
	fprintf(stderr, "open %s (%s): %d Hz\n", device, stream == SND_PCM_STREAM_CAPTURE ? "capture" : "playback", rate);

	if (handle == NULL) {

		fprintf(stderr, "open %s: rc=0 but handle is NULL\n", device);
		return NULL;
	}
 
	snd_pcm_hw_params_alloca(&params);
	snd_pcm_hw_params_any(handle, params);
	snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
	snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_S16_LE);
	snd_pcm_hw_params_set_channels(handle, params, 1);

	unsigned int r = rate;

	snd_pcm_hw_params_set_rate_near(handle, params, &r, 0);
 
	rc = snd_pcm_hw_params(handle, params);

	if (rc < 0) {

		fprintf(stderr, "hw_params %s: %s\n", device, snd_strerror(rc));
		snd_pcm_close(handle);
		return NULL;
	}
 
	return handle;
}

/* signal */

static void handle_sigint(int sig)
{
	fprintf(stderr, "** shutdown **\n");
	fprintf(stderr, "overruns: %d\n", overruns);
	exit(0);
}

/* main */
 
int main(void) 
{
	int rc;
	snd_pcm_t *source_handle, *sink_handle;
	snd_pcm_hw_params_t *params;
	uint16_t buf[1024];

	signal(SIGINT, handle_sigint);
	
	fprintf(stderr, "N7MKO Audio Console ver 0.1\n");
		
	source_handle = open_pcm(INPUT_DEVICE, SND_PCM_STREAM_CAPTURE, RATE);

	if (!source_handle) {
	
		fprintf(stderr, "open_pcm(): error\n");
		return -1;
	}

	filter_init();

	while (1) {

		rc = snd_pcm_readi(source_handle, buf, PERIOD_FRAMES);

		/* overrun condition */

		if (rc == -EPIPE) {

			overruns++;
			snd_pcm_prepare(source_handle); 
			continue;
		}

		/* other error condition */

		if (rc < 0) { 

			fprintf(stderr, "read: %s\n", snd_strerror(rc)); 
			break; 
		}

		/* write to output device or file */
		
		process_period(buf);

		// Todo

		// snd_pcm_writei(sink_handle, buf, PERIOD_FRAMES);
	}
	
	snd_pcm_close(source_handle);

	// todo: catch interrupt, print stats: overrun, etc.

	return 0;
}
