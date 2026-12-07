#pragma once
#include <stdint.h>

// The lab harness. Do not edit lab.c or lab.h: they check your work.

#define LAB_COUNT_PER_TASK 200000

typedef struct {
    uint32_t seq;
    int32_t value;
} lab_sample_t;

/** @brief Start the LED and print the lab banner. Call it first. */
void lab_init(void);

/** @brief TODO 1: report the counter after the loop. Prints PASS or FAIL when both tasks report. */
void lab_counter_report(int32_t counter);

/** @brief TODO 3: read the next sample from the sensor. */
void lab_sensor_read(lab_sample_t *sample);

/** @brief TODO 3: process one sample. Sometimes blocks for 300 ms. Prints PASS or FAIL every 500 samples. */
void lab_sensor_process(const lab_sample_t *sample);

/** @brief TODO 2 and 4: show the next color on the LED. Fast. */
void lab_led_next(void);

/** @brief TODO 2 and 4: count the press and log it. Fast. */
void lab_count_press(void);

/** @brief TODO 4: upload the press to the cloud. Slow: blocks for 1.5 s. */
void lab_upload_press(void);
