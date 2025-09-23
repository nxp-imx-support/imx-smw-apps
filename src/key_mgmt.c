/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file key_mgr.c
 * @brief Key management functionality for SMW test application
 * 
 * This file contains functions for managing cryptographic keys,
 * including device attestation key operations.
 */

#include <stdio.h>

#include "key_mgmt.h"

#define KEY_ID_NXP_DIE_ATTEST_AUTH_PRK     (0x7FFF8173UL)

/**
 * @brief Get the device attestation public key
 * 
 * This function exports the device attestation public key using the SMW library.
 * The key is retrieved using a predefined key ID and exported in hexadecimal format.
 * 
 * @param[out] pub_key_buff Buffer to store the exported public key data
 * @param[in] key_size Size of the public key buffer in bytes
 * 
 * @return int Status code indicating success or failure
 * @retval SMW_STATUS_OK Operation completed successfully
 * @retval SMW_STATUS_SYNTAX_ERROR Key export operation failed
 */
int get_die_attest_pub_key(unsigned char *pub_key_buff, size_t key_size)
{
	int status = SMW_STATUS_OK;
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;

	struct smw_keypair_gen keypair = { 
		.public_data = pub_key_buff,
		.public_length = key_size,
		.private_data = NULL,
		.private_length = 0
	};

	// Keypair buffer configuration
	struct smw_keypair_buffer smw_key_buff = {
		.format_name = SMW_KEY_FORMAT_NAME_HEX,
		.gen = keypair
	};

	// Key descriptor for die attest key
	struct smw_key_descriptor smw_key_desc = {
		.id = KEY_ID_NXP_DIE_ATTEST_AUTH_PRK,
		.buffer = &smw_key_buff
	};

	// Key export arguments
	struct smw_export_key_args smw_exp_key_args = {
		.version = 0,
		.key_descriptor = &smw_key_desc
	};

	// This function exports a Key.
	smw_status = smw_export_key(&smw_exp_key_args);
	if (SMW_STATUS_OK != smw_status) {
		status = SMW_STATUS_SYNTAX_ERROR;
        print_error("Device Attest public key reading error %d\n", smw_status);
		goto exit;
	}

	print_debug("Device attestation public key:\n0x");
	for (unsigned int i = 0; i < key_size; i++)
		print_debug("%02X", pub_key_buff[i]);
	print_debug("\n");

exit:
	return status;
}