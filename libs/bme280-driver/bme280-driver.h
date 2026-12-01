#pragma once
#ifndef BME280_DRIVER_H
#define BME280_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum bme280_status {

    BME280_OK,

    BME280_BAD_ARGUMENT,

    BME280_IO_ERROR,

    BME280_WRONG_DEVICE,

    BME280_TIMEOUT,

    BME280_UNIMPLEMENTED,

    BME280_NOT_INITIALIZED
};

typedef enum bme280_status bme280_status_t;

typedef bool (*bme280_read_fn)(void *interface, uint8_t reg,
                               uint8_t *buffer, size_t length);

typedef bool (*bme280_write_fn)(void *interface, uint8_t reg,
                                const uint8_t *data, size_t size);

typedef uint64_t (*bme280_time_us_fn)(void *interface);

typedef void (*bme280_log_fn)(void *interface, const char *message);

struct bme280_calibration {
    uint16_t dig_T1;
    int16_t dig_T2, dig_T3;
    uint16_t dig_P1;
    int16_t dig_P2, dig_P3, dig_P4, dig_P5;
    int16_t dig_P6, dig_P7, dig_P8, dig_P9;
    uint8_t dig_H1;
    int16_t dig_H2;
    uint8_t dig_H3;
    int16_t dig_H4, dig_H5;
    int8_t dig_H6;
};

typedef struct bme280_calibration bme280_calibration_t;

struct bme280 {

    void *interface;
    bme280_read_fn read;
    bme280_write_fn write;
    bme280_time_us_fn time_us;

    bme280_log_fn log;

    bool _init;
    bme280_calibration_t calibration;
    bool ready;
};

typedef struct bme280 bme280_t;

struct bme280_raw {
    uint32_t temperature;
    uint32_t pressure;
    uint16_t humidity;
};

typedef struct bme280_raw bme280_raw_t;

struct bme280_sample {
    int32_t temperature_centi_c;
    uint32_t pressure_pa;
    uint32_t humidity_milli_pct;
};

typedef struct bme280_sample bme280_sample_t;

bme280_status_t bme280_read_reg(bme280_t *sensor, uint8_t reg,
                                uint8_t *buffer, size_t length);

bme280_status_t bme280_write_reg(bme280_t *sensor, uint8_t reg,
                                 uint8_t value);

bme280_status_t bme280_check_id(bme280_t *sensor);

bme280_status_t bme280_init(bme280_t *sensor);

bme280_status_t bme280_measure_raw(bme280_t *sensor, bme280_raw_t *out);

bme280_status_t bme280_measure(bme280_t *sensor, bme280_sample_t *out);

#endif
