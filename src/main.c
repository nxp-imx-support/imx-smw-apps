#include <stdio.h>
#include <unistd.h>
#include <string.h>

#include "dev_mgmt.h"
#include "key_mgr.h"
#include "common.h"


void print_usage(const char *prog_name)
{
    printf("Usage: %s -o <operation>\n", prog_name);
    printf("Options:\n");
    printf("  -o <operation>   Operation to perform: uuid, cert, pubkey\n");
    printf("  -h               Show this help message\n");
}

int create_file(const unsigned char* filename, const unsigned char* data, unsigned int data_len)
{
	// Write data to file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file for writing");
        return -1;
    }

    size_t written = fwrite(data, 1, data_len, file);
    fclose(file);

    if (written != data_len) {
        fprintf(stderr, "Failed to write data to file\n");
        return -1;
    }

	return 0;
}

int main(int argc, char **argv)
{
    int opt;
    char *operation = NULL;

    while ((opt = getopt(argc, argv, "o:h")) != -1) {
        switch (opt) {
            case 'o':
                operation = optarg;
                break;
            case 'h':
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    if (!operation) {
        print_usage(argv[0]);
        return 1;
    }

	printf("Hello, from smw_test!\n");

	if (strcmp(operation, "uuid") == 0) {}

	int res;
	int status = SMW_STATUS_OK;

	res = smw_osal_lib_init();
	if (res != SMW_STATUS_OK) {
        printf("SMW library initialization failed %d\n", res);
		status = SMW_STATUS_SYNTAX_ERROR;
	}

    printf("\nPRINTING UUID\n\n");
    get_dev_uuid();
    printf("\nDONE - PRINTING UUID\n\n");

	printf("\nPRINTING DEV ATTESTATION CERT\n\n");
    get_dev_attest_data();
    printf("\nDONE - PRINTING DEV ATTESTATION CERT\n\n");

	printf("\nPRINTING DEVICE ATTESTATION PUBLIC KEY EXTRACT\n\n");
	get_die_attest_pub_key();
    printf("\nDONE - PRINTING DEVICE ATTESTATION PUBLIC KEY EXTRACT\n\n");


    return 0;
}

