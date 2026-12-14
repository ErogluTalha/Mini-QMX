#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Callback invoked from USB Host client task when decoded 48 kHz mono audio samples arrive.
// Samples are normalized floats in [-1.0f, +1.0f].
typedef void (*qmx_audio_cb_t)(const float* samples, size_t count, uint32_t sample_rate);

// Callback invoked when raw CAT bytes arrive on the QMX+ USB CDC-ACM Bulk IN endpoint.
typedef void (*qmx_cat_rx_cb_t)(const uint8_t* data, size_t len);

// Initialize ESP32-S3 USB-OTG Host stack and spawn daemon + composite QMX+ client tasks.
bool qmx_usb_host_init(qmx_audio_cb_t audio_cb, qmx_cat_rx_cb_t cat_rx_cb);

// Send bytes over QMX+ USB CDC-ACM Bulk OUT endpoint (non-blocking / short timeout).
bool qmx_usb_cdc_write(const uint8_t* data, size_t len);

// Connection / stream telemetry
bool     qmx_usb_is_connected();
bool     qmx_usb_is_cat_ready();
bool     qmx_usb_is_uac_streaming();
uint32_t qmx_usb_get_sample_rate();
uint8_t  qmx_usb_get_subframe_bytes();
uint8_t  qmx_usb_get_channels();
