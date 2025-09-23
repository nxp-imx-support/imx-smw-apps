/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file dev_mgmt.h
 * @brief Device management interface for SMW test framework
 * 
 * This header provides device management functionality including device UUID
 * retrieval, attestation data handling, and lifecycle management operations.
 */

#ifndef SMW_DEV_MGMT_H
#define SMW_DEV_MGMT_H

// #include "common.h"
#include <smw_device.h>

#include "common.h"

enum smw_status_code get_dev_uuid(unsigned char *uuid_buffer, size_t uuid_length);
enum smw_status_code get_dev_attest_data(unsigned char *in_nonce, size_t in_nonce_len, unsigned char *dev_attest_data, size_t *dev_attest_data_len);
enum smw_status_code get_dev_lc(void);

#endif // SMW_DEV_MGMT_H
