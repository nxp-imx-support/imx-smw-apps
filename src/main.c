/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 /**
  * @file main.c
  * @brief SMW test application main entry point
  * 
  * This file contains the main function and command line interface for the
  * SMW (Security MiddleWare) reference application. It provides device management
  * and key management operations through a command line interface that can be used 
  * as reference in developing custom applications.
  * 
  */

// Standard includes
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

// SMW includes
#include <smw_osal.h>

// Custom interface implementation includes
#include "dev_mgmt.h"
#include "key_mgmt.h"

// CLI and file operation includes
#include "cli_opts.h"
#include "file_ops.h"

int main(int argc, char **argv)
{

    // Parse CLI options and return the operation to be performed
    cli_options_t opts = {
        .in_nonce_filename = "",
        .out_filename = "out.bin"
    };

    operation_t operation = parse_cli_options(argc, argv, &opts);
    if (OP_NONE == operation) {
        print_error("ERROR: Parsing command line arguments failed\n");
        return EXIT_FAILURE;
    }

    // Default SMW status is error
	int status = SMW_STATUS_SYNTAX_ERROR;

    // Initialize SMW library
	status = smw_osal_lib_init();
	if (SMW_STATUS_OK != status) {
        print_error("ERROR: SMW library initialization failed %d\n", status);
        goto exit;
	}

    // Execute operations
    switch (operation) {
        case OP_UUID:
            #define UUID_LEN 16U

            unsigned char buffer[UUID_LEN];
            
            // Get device UUID data by calling SMW API
            if (SMW_STATUS_OK != get_dev_uuid(buffer, UUID_LEN)) {
                print_error("ERROR: Failed to retrieve device UUID\n");
                status = SMW_STATUS_SYNTAX_ERROR;
                goto exit;
            }

            create_file(opts.out_filename, buffer, UUID_LEN);
            printf("UUID data written to %s\n", opts.out_filename);
            break;

        case OP_LIFECYCLE:
            // Get device lifecycle by calling SMW API
            if (SMW_STATUS_OK != get_dev_lc()) {
                print_error("ERROR: Failed to retrieve device lifecycle state\n");
                status = SMW_STATUS_SYNTAX_ERROR;
                goto exit;
            }
            break;

        case OP_DEV_ATTEST_DATA:
            #define NONCE_DATA_LEN 16U
            size_t nonce_data_len = NONCE_DATA_LEN;
            
            unsigned char *in_nonce_data = read_file(opts.in_nonce_filename, &nonce_data_len);
            if (!in_nonce_data) {
                print_error("ERROR: Failed to read nonce data from file\n");
                status = SMW_STATUS_SYNTAX_ERROR;
                goto exit;
            }
        
            #define MIN_DEV_ATTEST_DATA_LEN 272U
            size_t dev_attest_data_len = MIN_DEV_ATTEST_DATA_LEN;
            unsigned char out_dev_attest_data[MIN_DEV_ATTEST_DATA_LEN];

            // Get device attestation data by calling SMW API
            if (SMW_STATUS_OK != get_dev_attest_data(in_nonce_data, NONCE_DATA_LEN, out_dev_attest_data, &dev_attest_data_len)) {
                print_error("ERROR: Failed to retrieve device attestation data\n");
                status = SMW_STATUS_SYNTAX_ERROR;
                FREE(in_nonce_data);
                goto exit;
            }
            FREE(in_nonce_data);

            create_file(opts.out_filename, out_dev_attest_data, dev_attest_data_len);

            printf("Device Attestation Data written to %s\n", opts.out_filename);
            break;
            
        case OP_DIE_ATTEST_PUB_KEY:
            #define ECCP384_PKEY_RAW_SIZE   96U // 48(x) + 48 (y) coordinates

	        unsigned char key_buff[ECCP384_PKEY_RAW_SIZE];

            // Get die attestation public key by calling SMW API
            if (SMW_STATUS_OK != get_die_attest_pub_key(key_buff, ECCP384_PKEY_RAW_SIZE)) {
                print_error("ERROR: Failed to retrieve die attestation public key\n");
                status = SMW_STATUS_SYNTAX_ERROR;
                goto exit;
            }

            create_file(opts.out_filename, key_buff, sizeof(key_buff));

            printf("NXP DIE ATTEST Public Key written to %s\n", opts.out_filename);
            break;
            
        default:
            print_error("ERROR: Unknown operation\n");
            return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;

exit:
    return EXIT_FAILURE;
}

