#include "audio.h"
#include "common.h"

// Credits: https://gargaj.github.io/audio-for-dummies/

#include <mmdeviceapi.h>
#include <audioclient.h>

static constexpr int g_sample_rate = 44100;
static constexpr int g_channel_count = 2;
static constexpr int g_sample_size = sizeof(short);

static WAVEFORMATEX s_wave_format = {
	WAVE_FORMAT_PCM,
	g_channel_count,
	g_sample_rate,
	g_sample_rate * g_sample_size * g_channel_count,
	g_sample_size * g_channel_count,
	8 *  g_sample_size,
	0,
};

static IMMDeviceEnumerator* s_enumerator = nullptr;
static IMMDevice* s_device = nullptr;
static IAudioClient* s_audioClient = nullptr;
static IAudioRenderClient* s_audioRenderClient = nullptr;
static IAudioClock* s_audioClock = nullptr;
static u32 s_bufferFrameCount = 0;
static bool s_shouldExit = false;
static bool s_inThread = false;
static HANDLE s_thread_handle;
static u64 s_clock_freq = 0;
static u64 s_audio_time_seconds = 0;

void FillBuffer(u32 frame_count) {
	static constexpr u32 bytes_per_frame = g_sample_size * g_channel_count;
	u8* buffer = nullptr;
	s_audioRenderClient->GetBuffer(frame_count, &buffer);
	// SMOL_TODO: read frames from sointu/wavesabre/whatever into frames_read var here!!
	u32 frames_read = 0;
	memset(buffer + frames_read * bytes_per_frame, 0, (frame_count - frames_read) * bytes_per_frame);
	s_audioRenderClient->ReleaseBuffer(frame_count, 0);
}

DWORD __stdcall ThreadProc(LPVOID param) {
	FillBuffer(s_bufferFrameCount);
	if(s_audioClient->Start() != S_OK) return 0;
	//auto hr = s_audioClient->Start();
	//if(FAILED(hr)) __debugbreak();

	s_shouldExit = false;
	s_inThread = true;
	while(!s_shouldExit) {
		u32 num_frames_padding = 0;
		s_audioClient->GetCurrentPadding(&num_frames_padding);

		const u32 frames_remaining = s_bufferFrameCount - num_frames_padding;
		if(frames_remaining) FillBuffer(frames_remaining);
		Sleep(3);
	}
	s_audioClient->Stop();
	s_inThread = false;
	return 0;
}

bool Audio_Init() {
	if(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED) != S_OK) return false;
	if(CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&s_enumerator) != S_OK) return false;
	if(s_enumerator->GetDefaultAudioEndpoint(EDataFlow::eRender, ERole::eConsole, &s_device) != S_OK) return false;
	if(s_device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void**)&s_audioClient) != S_OK) return false;
	const REFERENCE_TIME buffer_duration = 10000000;
	if(s_audioClient->Initialize(AUDCLNT_SHAREMODE::AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY, buffer_duration, 0, &s_wave_format, 0) != S_OK) return false;
	if(s_audioClient->GetBufferSize(&s_bufferFrameCount) != S_OK) return false;
	if(s_audioClient->GetService(__uuidof(IAudioRenderClient), (void**)&s_audioRenderClient) != S_OK) return false;
	if(s_audioClient->GetService(__uuidof(IAudioClock), (void**)&s_audioClock) != S_OK) return false;
	if(s_audioClock->GetFrequency(&s_clock_freq) != S_OK) return false;

	DWORD threadID = 0;
	s_thread_handle = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, (LPDWORD)&threadID);
	if(!s_thread_handle) return false;

	SetThreadPriority(s_thread_handle, THREAD_PRIORITY_TIME_CRITICAL);

	return true;
}

void Audio_Update() {
	u64 pos = 0;
	if(s_audioClock->GetPosition(&pos, nullptr) != S_OK) return;
	s_audio_time_seconds = pos / (double)s_clock_freq;
}

void Audio_Destroy() {
	s_shouldExit = true;
	while(s_inThread) Sleep(3);
	if(s_thread_handle) {
		CloseHandle(s_thread_handle);
		s_thread_handle = nullptr;
	}

	s_audioClock->Release();
	s_audioRenderClient->Release();
	s_audioClient->Release();
	s_device->Release();
	s_enumerator->Release();
}