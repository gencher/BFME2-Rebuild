/* BFME-ALTERED: TheSuperHackers/miles-sdk-stub mss/mss.h (upstream commit 6e32700d7ba4b4713a03bf1f5ffc3b0ac8d17264, blob 2cc7bdee792f9dad2cb83a5017fe9079a3f799a5) altered for the Battle for Middle-earth II rebuild. A MODIFIED VERSION of the stub, not the original; the upstream notice below applies unchanged. */
/**
 * @file
 *
 * @author OmniBlade
 *
 * @brief Stub library containing subset of functions from mss32.dll as used by the W3D engine.
 *
 * @copyright This is free software: you can redistribute it and/or
 *            modify it under the terms of the GNU General Public License
 *            as published by the Free Software Foundation, either version
 *            3 of the License, or (at your option) any later version.
 *            A full copy of the GNU General Public License can be found in
 *            LICENSE
 */

/*
 * A clean-room declaration stub for the Miles Sound System 6.6g interface that
 * baseline/game.dat imports from mss32.dll. It is not the Miles SDK and holds no
 * text from it.
 *
 * - Functions: exactly the 85 __stdcall imports of baseline/game.dat. Each
 *   name and argument size (_AIL_name@N) is from its import table; every
 *   declaration's argument count times four equals that N.
 * - Parameter and return types: miles-sdk-stub, Zero Hour's MilesAudioManager
 *   call sites, and the retail call sites (float or integer pushes, pointers to
 *   locals, how a result is tested). A result retail never reads is declared
 *   void.
 * - Handles and scalar types follow the rebuild's ledger, which spells Zero
 *   Hour's sample, stream and 3D handles as void * and U32 as unsigned int;
 *   nothing in the binary tells the underlying types apart.
 * - Constants and structures: only those Zero Hour's MilesAudioManager uses,
 *   with the values miles-sdk-stub gives; retail confirms the ones noted.
 *
 * Every call through these declarations goes through the import slot
 * __imp__AIL_name@N, as all of retail's calls do.
 */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int U32;
typedef int S32;
typedef float F32;

/* Opaque handles. H3DSAMPLE is an H3DPOBJECT: the 3D position and orientation
 * calls take a 3D sample or the listener. */
typedef void *HSAMPLE;
typedef void *HSTREAM;
typedef void *H3DPOBJECT;
typedef H3DPOBJECT H3DSAMPLE;
typedef void *HDIGDRIVER;
typedef void *HMDIDRIVER;
typedef void *HDLSDEVICE;
typedef U32 HPROVIDER;
typedef U32 HPROENUM;
typedef S32 M3DRESULT;

typedef void *AILLPDIRECTSOUND;
typedef void *AILLPDIRECTSOUNDBUFFER;

/* Nine words; retail copies it whole and reads data_ptr, data_len, rate, bits
 * and channels at +4, +8, +0xC, +0x10 and +0x14. */
typedef struct _AILSOUNDINFO
{
    S32 format;
    const void *data_ptr;
    U32 data_len;
    U32 rate;
    S32 bits;
    S32 channels;
    U32 samples;
    U32 block_size;
    const void *initial_ptr;
} AILSOUNDINFO;

/* Retail passes DP_FILTER as 1 to AIL_set_sample_processor. */
typedef enum
{
    DP_ASI_DECODER = 0, // Must be "ASI codec stream" provider
    DP_FILTER, // Must be "MSS pipeline filter" provider
    DP_MERGE, // Must be "MSS mixer" provider
    N_SAMPLE_STAGES, // Placeholder for end of list (= # of valid stages)
    SAMPLE_ALL_STAGES // Used to signify all pipeline stages, for shutdown
} SAMPLESTAGE;

#define AILCALLBACK __stdcall

/* File callbacks as Zero Hour defines its streaming callbacks: the file handle is a U32. */
typedef U32 (AILCALLBACK *AIL_file_open_callback)(const char *file_name, U32 *file_handle);
typedef void (AILCALLBACK *AIL_file_close_callback)(U32 file_handle);
typedef S32 (AILCALLBACK *AIL_file_seek_callback)(U32 file_handle, S32 offset, U32 type);
typedef U32 (AILCALLBACK *AIL_file_read_callback)(U32 file_handle, void *buffer, U32 bytes);
typedef void (AILCALLBACK *AIL_stream_callback)(HSTREAM stream);
typedef void (AILCALLBACK *AIL_3dsample_callback)(H3DSAMPLE sample);
typedef void (AILCALLBACK *AIL_sample_callback)(HSAMPLE sample);

#define MSS_IMPORT __declspec(dllimport)

/* Zero Hour spells two imports by these older names. */
#define AIL_set_3D_object_user_data AIL_set_3D_user_data
#define AIL_3D_open_listener AIL_open_3D_listener

#define HPROENUM_FIRST 0

/* Retail passes AIL_3D_HEADPHONE as 1 to AIL_set_3D_speaker_type. */
#define AIL_3D_2_SPEAKER 0
#define AIL_3D_HEADPHONE 1
#define AIL_3D_SURROUND 2
#define AIL_3D_4_SPEAKER 3
#define AIL_3D_51_SPEAKER 4
#define AIL_3D_71_SPEAKER 5

/* Declared by miles-sdk-stub. The user-data value is an S32 where the stub has
 * void *: Zero Hour indexes an array with it and stores i + 1, and retail stores
 * a list count. */
MSS_IMPORT S32 __stdcall AIL_startup(void);
MSS_IMPORT void __stdcall AIL_shutdown(void);
MSS_IMPORT char *__stdcall AIL_set_redist_directory(const char *dir);
MSS_IMPORT S32 __stdcall AIL_set_preference(U32 number, S32 value);
MSS_IMPORT void __stdcall AIL_mem_free_lock(void *ptr);
MSS_IMPORT S32 __stdcall AIL_quick_startup(
    S32 use_digital, S32 use_MIDI, U32 output_rate, S32 output_bits, S32 output_channels);
MSS_IMPORT void __stdcall AIL_quick_handles(HDIGDRIVER *pdig, HMDIDRIVER *pmdi, HDLSDEVICE *pdls);
MSS_IMPORT void __stdcall AIL_set_file_callbacks(AIL_file_open_callback opencb, AIL_file_close_callback closecb,
    AIL_file_seek_callback seekcb, AIL_file_read_callback readcb);
MSS_IMPORT S32 __stdcall AIL_WAV_info(const void *data, AILSOUNDINFO *info);
MSS_IMPORT S32 __stdcall AIL_decompress_ADPCM(const AILSOUNDINFO *info, void **outdata, U32 *outsize);
MSS_IMPORT void __stdcall AIL_get_DirectSound_info(HSAMPLE sample, AILLPDIRECTSOUND *lplpDS, AILLPDIRECTSOUNDBUFFER *lplpDSB);
MSS_IMPORT S32 __stdcall AIL_enumerate_filters(HPROENUM *next, HPROVIDER *dest, char **name);
MSS_IMPORT S32 __stdcall AIL_enumerate_3D_providers(HPROENUM *next, HPROVIDER *dest, char **name);
MSS_IMPORT M3DRESULT __stdcall AIL_open_3D_provider(HPROVIDER lib);
MSS_IMPORT void __stdcall AIL_close_3D_provider(HPROVIDER lib);
MSS_IMPORT void __stdcall AIL_set_3D_speaker_type(HPROVIDER lib, S32 speaker_type);
MSS_IMPORT H3DPOBJECT __stdcall AIL_open_3D_listener(HPROVIDER lib);
MSS_IMPORT void __stdcall AIL_close_3D_listener(H3DPOBJECT listener);

MSS_IMPORT HSAMPLE __stdcall AIL_allocate_sample_handle(HDIGDRIVER dig);
MSS_IMPORT void __stdcall AIL_release_sample_handle(HSAMPLE sample);
MSS_IMPORT void __stdcall AIL_init_sample(HSAMPLE sample);
MSS_IMPORT S32 __stdcall AIL_set_sample_file(HSAMPLE sample, const void *file_image, S32 block);
MSS_IMPORT void __stdcall AIL_start_sample(HSAMPLE sample);
MSS_IMPORT void __stdcall AIL_stop_sample(HSAMPLE sample);
MSS_IMPORT void __stdcall AIL_resume_sample(HSAMPLE sample);
MSS_IMPORT void __stdcall AIL_set_sample_playback_rate(HSAMPLE sample, S32 playback_rate);
MSS_IMPORT S32 __stdcall AIL_sample_playback_rate(HSAMPLE sample);
MSS_IMPORT void __stdcall AIL_set_sample_loop_count(HSAMPLE sample, S32 count);
MSS_IMPORT void __stdcall AIL_set_sample_volume_pan(HSAMPLE sample, F32 volume, F32 pan);
MSS_IMPORT void __stdcall AIL_sample_volume_pan(HSAMPLE sample, F32 *volume, F32 *pan);
MSS_IMPORT void __stdcall AIL_set_sample_user_data(HSAMPLE sample, U32 index, S32 value);
MSS_IMPORT HPROVIDER __stdcall AIL_set_sample_processor(HSAMPLE sample, SAMPLESTAGE pipeline_stage, HPROVIDER provider);
MSS_IMPORT void __stdcall AIL_set_filter_sample_preference(HSAMPLE sample, const char *name, const void *val);
MSS_IMPORT AIL_sample_callback __stdcall AIL_register_EOS_callback(HSAMPLE sample, AIL_sample_callback EOS);

MSS_IMPORT H3DSAMPLE __stdcall AIL_allocate_3D_sample_handle(HPROVIDER lib);
MSS_IMPORT void __stdcall AIL_release_3D_sample_handle(H3DSAMPLE sample);
MSS_IMPORT S32 __stdcall AIL_set_3D_sample_file(H3DSAMPLE sample, const void *file_image);
MSS_IMPORT void __stdcall AIL_start_3D_sample(H3DSAMPLE sample);
MSS_IMPORT void __stdcall AIL_stop_3D_sample(H3DSAMPLE sample);
MSS_IMPORT void __stdcall AIL_resume_3D_sample(H3DSAMPLE sample);
MSS_IMPORT U32 __stdcall AIL_3D_sample_offset(H3DSAMPLE sample);
MSS_IMPORT S32 __stdcall AIL_3D_sample_playback_rate(H3DSAMPLE sample);
MSS_IMPORT void __stdcall AIL_set_3D_sample_playback_rate(H3DSAMPLE sample, S32 playback_rate);
MSS_IMPORT void __stdcall AIL_set_3D_sample_loop_count(H3DSAMPLE sample, U32 count);
MSS_IMPORT void __stdcall AIL_set_3D_sample_volume(H3DSAMPLE sample, F32 volume);
MSS_IMPORT void __stdcall AIL_set_3D_sample_distances(H3DSAMPLE sample, F32 max_dist, F32 min_dist);
MSS_IMPORT void __stdcall AIL_set_3D_sample_effects_level(H3DSAMPLE sample, F32 effect_level);
MSS_IMPORT void __stdcall AIL_set_3D_sample_occlusion(H3DSAMPLE sample, F32 occlusion);
MSS_IMPORT void __stdcall AIL_set_3D_position(H3DPOBJECT obj, F32 X, F32 Y, F32 Z);
MSS_IMPORT void __stdcall AIL_set_3D_orientation(
    H3DPOBJECT obj, F32 X_face, F32 Y_face, F32 Z_face, F32 X_up, F32 Y_up, F32 Z_up);
MSS_IMPORT void __stdcall AIL_set_3D_user_data(H3DPOBJECT obj, U32 index, S32 value);
MSS_IMPORT AIL_3dsample_callback __stdcall AIL_register_3D_EOS_callback(H3DSAMPLE sample, AIL_3dsample_callback EOS);

MSS_IMPORT HSTREAM __stdcall AIL_open_stream(HDIGDRIVER dig, const char *filename, S32 stream_mem);
MSS_IMPORT void __stdcall AIL_close_stream(HSTREAM stream);
MSS_IMPORT void __stdcall AIL_start_stream(HSTREAM stream);
MSS_IMPORT void __stdcall AIL_pause_stream(HSTREAM stream, S32 onoff);
MSS_IMPORT void __stdcall AIL_set_stream_playback_rate(HSTREAM stream, S32 rate);
MSS_IMPORT void __stdcall AIL_stream_ms_position(HSTREAM stream, S32 *total_milliseconds, S32 *current_milliseconds);
MSS_IMPORT void __stdcall AIL_set_stream_ms_position(HSTREAM stream, S32 pos);
MSS_IMPORT S32 __stdcall AIL_stream_loop_count(HSTREAM stream);
MSS_IMPORT void __stdcall AIL_set_stream_loop_count(HSTREAM stream, S32 count);
MSS_IMPORT void __stdcall AIL_set_stream_volume_pan(HSTREAM stream, F32 volume, F32 pan);
MSS_IMPORT AIL_stream_callback __stdcall AIL_register_stream_callback(HSTREAM stream, AIL_stream_callback callback);

/* BFME2 additions: imports miles-sdk-stub does not declare and Zero Hour's
 * engine does not call. Types are from the retail call sites; parameters are
 * named only where those sites show their use. */
MSS_IMPORT void __stdcall AIL_serve(void);
MSS_IMPORT U32 __stdcall AIL_ms_count(void);
MSS_IMPORT void __stdcall AIL_lock_mutex(void);
MSS_IMPORT void __stdcall AIL_unlock_mutex(void);
MSS_IMPORT void __stdcall AIL_quick_shutdown(void);
MSS_IMPORT S32 __stdcall AIL_get_preference(U32 number);
/* Retail tests the provider's room type against -1. */
MSS_IMPORT S32 __stdcall AIL_3D_room_type(HPROVIDER lib);
MSS_IMPORT void __stdcall AIL_set_3D_room_type(HPROVIDER lib, S32 room_type);
MSS_IMPORT void __stdcall AIL_set_digital_master_room_type(HDIGDRIVER dig, S32 room_type);
/* Retail passes the selected provider and 0.0f. */
MSS_IMPORT void __stdcall AIL_set_3D_rolloff_factor(HPROVIDER lib, F32 factor);
/* Retail compares the status with 4. */
MSS_IMPORT U32 __stdcall AIL_sample_status(HSAMPLE sample);
MSS_IMPORT U32 __stdcall AIL_3D_sample_status(H3DSAMPLE sample);
MSS_IMPORT U32 __stdcall AIL_sample_position(HSAMPLE sample);
/* Retail fills a sample from a parsed AILSOUNDINFO: the format from its bits and
 * channels with 0 flags, then data_ptr and data_len. */
MSS_IMPORT void __stdcall AIL_set_sample_type(HSAMPLE sample, S32 format, U32 flags);
MSS_IMPORT void __stdcall AIL_set_sample_address(HSAMPLE sample, const void *start, U32 len);
MSS_IMPORT void __stdcall AIL_set_3D_sample_info(H3DSAMPLE sample, const AILSOUNDINFO *info);
/* Two floats; retail's default pair is 1.0f, 0.0f. */
MSS_IMPORT void __stdcall AIL_set_sample_reverb_levels(HSAMPLE sample, F32, F32);
MSS_IMPORT void __stdcall AIL_set_stream_reverb_levels(HSTREAM stream, F32, F32);
MSS_IMPORT void __stdcall AIL_service_stream(HSTREAM stream, S32);
/* Retail reads only the first output, an integer, and passes 0 for the rest. */
MSS_IMPORT void __stdcall AIL_stream_info(HSTREAM stream, S32 *, S32 *, S32 *, S32 *);
MSS_IMPORT void __stdcall AIL_set_stream_user_data(HSTREAM stream, U32 index, S32 value);
MSS_IMPORT S32 __stdcall AIL_stream_user_data(HSTREAM stream, U32 index);

#ifdef __cplusplus
} // extern "C"
#endif
