#ifndef MATRIX_AUDIO_BACKEND_H
#define MATRIX_AUDIO_BACKEND_H

/*
 * MATRIX BLUETOOTH ENGINE — backend boundary.
 *
 * This interface is intentionally capability-oriented. Implementations must
 * be backed by PS3 APIs verified on the target firmware; do not report a
 * capability as available merely because a headset is nearby.
 */

typedef enum {
    MATRIX_AUDIO_TRANSPORT_NONE = 0,
    MATRIX_AUDIO_TRANSPORT_BLUETOOTH,
    MATRIX_AUDIO_TRANSPORT_USB
} matrix_audio_transport;

typedef enum {
    MATRIX_AUDIO_STATUS_UNAVAILABLE = 0,
    MATRIX_AUDIO_STATUS_READY,
    MATRIX_AUDIO_STATUS_CONNECTED,
    MATRIX_AUDIO_STATUS_ERROR
} matrix_audio_status;

typedef struct {
    matrix_audio_transport transport;
    matrix_audio_status status;
    char name[64];
    unsigned int supports_playback;
    unsigned int supports_microphone;
    unsigned int supports_stereo;
} matrix_audio_device;

typedef struct {
    unsigned int bluetooth_discovery;
    unsigned int bluetooth_pairing;
    unsigned int bluetooth_a2dp_playback;
    unsigned int usb_audio_playback;
    unsigned int microphone_capture;
    unsigned int system_game_audio_routing;
} matrix_audio_capabilities;

/* Backend implementations are added only after their PS3 API is verified. */
int matrix_audio_query_capabilities(matrix_audio_capabilities *out);
int matrix_audio_enumerate(matrix_audio_device *devices, unsigned int capacity,
                           unsigned int *count);
int matrix_audio_connect(unsigned int device_index);
int matrix_audio_disconnect(void);
int matrix_audio_set_volume(float normalized_volume);

#endif
