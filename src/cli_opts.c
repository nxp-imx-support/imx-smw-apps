/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <string.h>

#include "cli_opts.h"

// Short getopt options string
static const char *dev_mgmt_short_opts = "ulan:ho:";

// Define options based on interface
static const struct option dev_mgmt_options[] = {
    {"uuid", no_argument, 0, 'u'},
    {"lifecycle", no_argument, 0, 'l'},
    {"dev-attest-data", no_argument, 0, 'a'},
    {"nonce", required_argument, 0, 'n'},
    {"help", no_argument, 0, 'h'},
    {"output", required_argument, 0, 'o'},
    {0, 0, 0, 0}
};

// Short getopt options string
static const char *key_mgmt_short_opts = "aho:";

// Define options based on interface
static const struct option key_mgmt_options[] = {
    {"die-attest-pub-key", no_argument, 0, 'a'},
    {"help", no_argument, 0, 'h'},
    {"output", required_argument, 0, 'o'},
    {0, 0, 0, 0}
};

/**
 * @brief Print usage information for the command line interface
 * 
 * This function displays the complete usage information including available
 * interfaces, options for each interface, general options, and usage examples.
 * 
 * @param prog_name The name of the program executable
 */
void print_usage(const char *prog_name)
{
    printf("\nUsage: %s <interface> [options] --output/-o <file>\n", prog_name);
    printf("\nInterface:\n");
    printf("  dev-mgmt         Device management operations\n");
    printf("  key-mgmt         Key management operations\n");
    
    printf("\nDevice Management Options (dev-mgmt):\n");
    printf("  --uuid/-u        Get device UUID\n");
    printf("  --lifecycle/-l        Get device Lifecycle\n");
    printf("  --dev-attest-data/-a, --nonce/-n <file>  Get device attestation data\n");
    
    printf("\nKey Management Options (key-mgmt):\n");
    printf("  --die-attest-pub-key, -a    Get die attestation public key\n");
    
    printf("\nGeneral Options:\n");
    printf("  -h               Show this help message\n");
    
    printf("\nExamples:\n");
    printf("  %s dev-mgmt --uuid --output uuid.bin\n", prog_name);
    printf("  %s dev-mgmt --dev-attest-data --nonce nonce.bin --output dev_attest_data.bin\n", prog_name);
    printf("  %s key-mgmt --die-attest-pub-key --output die_attest_pubkey.bin\n", prog_name);
}

/**
 * @brief Parse command line interface options and arguments
 * 
 * This function parses the command line arguments to determine the interface
 * (dev-mgmt or key-mgmt), operation to perform, and associated options.
 * It validates the arguments and populates the cli_options structure with
 * the parsed values.
 * 
 * @param[in] argc Number of command line arguments
 * @param[in] argv Array of command line argument strings
 * @param[out] opts Pointer to cli_options structure to populate with parsed options
 * 
 * @return operation_t The parsed operation type, or OP_NONE if parsing failed
 */
operation_t parse_cli_options(int argc, char **argv, struct cli_options *opts) {
    
    int opt;
    interface_t interface = IF_NONE;
    operation_t operation = OP_NONE;
    
    // Check if there is at least one argument for the interface
    if (argc < 2) {
        print_error("ERROR: Must specify an interface (dev-mgmt or key-mgmt)\n");
        print_usage(argv[0]);
        return OP_NONE;
    }
    
    // Parse the first argument as interface
    if (!(strncmp(argv[1], "dev-mgmt", 8))) {
        interface = IF_DEV_MGMT;
    } else if (!(strncmp(argv[1], "key-mgmt", 8))) {
        interface = IF_KEY_MGMT;
    } else {
        print_error("ERROR: Invalid interface '%s'. Must be 'dev-mgmt' or 'key-mgmt'\n", argv[1]);
        print_usage(argv[0]);
        return OP_NONE;
    }

    print_debug("\nNOTE: Default output filename \"out.bin\" will be used if no output file specified\n\n");

    // Reset getopt for parsing from argv[1] onwards
    optind = 2; // Start parsing from the second argument (after interface)
    
    if (IF_DEV_MGMT == interface) {
        while ((opt = getopt_long(argc, argv, dev_mgmt_short_opts, dev_mgmt_options, NULL)) != -1) {
            switch (opt) {
                case 'u':
                    VALIDATE_SINGLE_OPERATION();
                    operation = OP_UUID;
                    break;
                case 'a':
                    VALIDATE_SINGLE_OPERATION();
                    operation = OP_DEV_ATTEST_DATA;
                    break;
                case 'l':
                    VALIDATE_SINGLE_OPERATION();
                    operation = OP_LIFECYCLE;
                    break;
                case 'n':
                    if (OP_DEV_ATTEST_DATA != operation) {
                        print_error("ERROR: Nonce file is only valid with --dev-attest-data/-a opeartion\n");
                        print_usage(argv[0]);
                        return OP_NONE;
                    }
                    memset(opts->in_nonce_filename, 0, sizeof(opts->in_nonce_filename)); // Empty the nonce filename buffer first
                    snprintf(opts->in_nonce_filename, sizeof(opts->in_nonce_filename), "%s", optarg);
                    break;
                case 'o':
                    memset(opts->out_filename, 0, sizeof(opts->out_filename)); // Empty the output filename buffer first
                    snprintf(opts->out_filename, sizeof(opts->out_filename), "%s", optarg);
                    break;
                case 'h':
                default:
                    print_usage(argv[0]);
                    return OP_NONE;
            }
        }
    } else if (IF_KEY_MGMT == interface) {
        while ((opt = getopt_long(argc, argv, key_mgmt_short_opts, key_mgmt_options, NULL)) != -1) {
            switch (opt) {
                case 'a':
                    VALIDATE_SINGLE_OPERATION();
                    operation = OP_DIE_ATTEST_PUB_KEY;
                    break;
                case 'o':
                    memset(opts->out_filename, 0, sizeof(opts->out_filename)); // Empty the output filename buffer first
                    snprintf(opts->out_filename, sizeof(opts->out_filename), "%s", optarg);
                    // strncpy(opts->out_filename, optarg, strlen(optarg) + 1);
                    break;
                case 'h':
                default:
                    print_usage(argv[0]);
                    return OP_NONE;
            }
        }
    }

    // Validate required inputs per operation
    switch(operation) {
        case OP_DEV_ATTEST_DATA:
            if (!(strlen(opts->in_nonce_filename))) {
                print_error("ERROR: Nonce file is required for device attestation data\n");
                print_usage(argv[0]);
                return OP_NONE;
            }
            break;
        default:
            break;
    }

    // Validate that an operation was specified
    if (OP_NONE == operation) {
        print_error("ERROR: Must specify an operation\n");
        print_usage(argv[0]);
        return OP_NONE;
    }

    return operation;
}