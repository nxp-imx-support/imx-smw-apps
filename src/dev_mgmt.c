/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file dev_mgmt.c
 * @brief Device management functions for SMW (Security Middleware) operations
 * 
 * This file contains functions for managing device-specific operations
 */

#include <stdio.h>
#include <string.h>

#include "dev_mgmt.h"

/**
 * @brief Get device UUID from the security subsystem
 * 
 * This function retrieves the unique identifier (UUID) of the device
 * from the specified security subsystem.
 * 
 * @param[out] uuid_buffer Pointer to buffer where UUID will be stored
 * @param[in] uuid_len Length of the UUID buffer
 * @return enum smw_status_code SMW_STATUS_OK on success, error code otherwise
 */
enum smw_status_code get_dev_uuid(unsigned char *uuid_buffer, size_t uuid_len)
{
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;

	struct smw_device_uuid_args smw_args = {
        .subsystem_name = SMW_SUBSYSTEM_NAME_ELE,
        .uuid_length = uuid_len,
        .uuid = uuid_buffer
    };

	smw_status = smw_device_get_uuid(&smw_args);
	if (SMW_STATUS_OK != smw_status) {
		print_error("SMW API: UUID reading error %d\n", smw_status);
		return smw_status;
	}

	print_debug("UUID (in hex): ");
	for (unsigned int i = 0; i < smw_args.uuid_length; i++)
		print_debug("%02X", uuid_buffer[i]);
	print_debug("\n");

	return smw_status;
}

/**
 * @brief Get device lifecycle state from the security subsystem
 * 
 * This function retrieves the current lifecycle state of the device
 * from the specified security subsystem and displays it.
 * 
 * @return enum smw_status_code SMW_STATUS_OK on success, error code otherwise
 */
enum smw_status_code get_dev_lc(void)
{
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;

	struct smw_device_lifecycle_args smw_dev_lc_args = {
        .subsystem_name = SMW_SUBSYSTEM_NAME_ELE
    };

	smw_status = smw_device_get_lifecycle(&smw_dev_lc_args);
	if (SMW_STATUS_OK != smw_status) {
        print_error("SMW API: LC reading error %d\n", smw_status);
		return smw_status;
	}

	printf("LC: 0x%02X\n", smw_dev_lc_args.lifecycle_name);

	return smw_status;
}

/**
 * @brief Get device attestation data from the security subsystem
 * 
 * This function retrieves device attestation data using a provided nonce
 * challenge from the specified security subsystem. The attestation data
 * is returned in the provided buffer.
 * 
 * @param[in] in_nonce Pointer to the input nonce/challenge data
 * @param[in] in_nonce_len Length of the input nonce in bytes
 * @param[out] dev_attest_data Pointer to buffer to store the attestation data
 * @param[in,out] dev_attest_data_len Pointer to size of attestation data buffer (input),
 *                            updated with actual attestation data length (output)
 * 
 * @return enum smw_status_code SMW_STATUS_OK on success, error code otherwise
 */
enum smw_status_code get_dev_attest_data(unsigned char *in_nonce, 
										 size_t in_nonce_len,
										 unsigned char *dev_attest_data, 
										 size_t *dev_attest_data_len)
{
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;

	print_debug("Input NONCE:\n0x");
	for (size_t i = 0; i < in_nonce_len; i++)
		print_debug("%02X", in_nonce[i]);
	print_debug("\n");

	struct smw_device_attestation_args smw_dev_attest_args = {
		.subsystem_name = SMW_SUBSYSTEM_NAME_ELE,
		.challenge = in_nonce,
		.challenge_length = in_nonce_len,
		.certificate = dev_attest_data,
		.certificate_length = *dev_attest_data_len
	};

	smw_status = smw_device_attestation(&smw_dev_attest_args);
	if (SMW_STATUS_OK != smw_status) {
        print_error("SMW API: Certificate reading error %d\n", smw_status);
		return smw_status;
	}

	// Overwrite the length of the attestation data from the device attestation API
	*dev_attest_data_len = smw_dev_attest_args.certificate_length;

	print_debug("Certificate:\n0x");
	for (unsigned int i = 0; i < smw_dev_attest_args.certificate_length; i++)
		print_debug("%02X", dev_attest_data[i]);
	print_debug("\n");

	return smw_status;
}
