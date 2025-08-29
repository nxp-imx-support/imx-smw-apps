
#include <stdio.h>

#include "dev_mgmt.h"

#define MAX_UUID_LEN 16U

int get_dev_uuid(void)
{
	// int res;
	int status = SMW_STATUS_OK;
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;
	unsigned char buffer[MAX_UUID_LEN];

	struct smw_device_uuid_args smw_args = {
        .subsystem_name = SMW_SUBSYSTEM_NAME_ELE,
        .uuid_length = MAX_UUID_LEN,
        .uuid = buffer
    };

	smw_status = smw_device_get_uuid(&smw_args);
	if (smw_status != SMW_STATUS_OK) {
		status = SMW_STATUS_SYNTAX_ERROR;
		printf("UUID reading error %d\n", smw_status);
		goto exit;
	}

	printf("UUID is 0x");
	for (int i = 0; i < smw_args.uuid_length; i++)
		printf("%02X", buffer[i]);

	printf("\n");

exit:
	return status;
}

int get_dev_lc(void)
{
	int status = SMW_STATUS_OK;
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;
	unsigned char buffer[MAX_UUID_LEN];

	struct smw_device_lifecycle_args smw_dev_lc_args = {
        .subsystem_name = SMW_SUBSYSTEM_NAME_ELE
    };

	smw_status = smw_device_get_lifecycle(&smw_dev_lc_args);
	if (smw_status != SMW_STATUS_OK) {
		status = SMW_STATUS_SYNTAX_ERROR;
        printf("UUID reading error %d\n", smw_status);
		goto exit;
	}

	printf("LC is 0x\n", smw_dev_lc_args.lifecycle_name);

exit:
	return status;
}

#define NONCE_LEN 16U
#define DEVICE_ATTEST_RET_DATA_LEN 2000U

int get_dev_attest_data(void)
{
	int status = SMW_STATUS_OK;
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;
	unsigned char cert_buf[DEVICE_ATTEST_RET_DATA_LEN];
	unsigned char *nonce = "devicechallenges";
	unsigned int nonce_length = NONCE_LEN;

	struct smw_device_attestation_args smw_dev_attest_args = {
		.subsystem_name = SMW_SUBSYSTEM_NAME_ELE,
		.challenge = nonce,
		.challenge_length = NONCE_LEN,
		.certificate = cert_buf,
		.certificate_length = DEVICE_ATTEST_RET_DATA_LEN
	};


	smw_status = smw_device_attestation(&smw_dev_attest_args);
	if (smw_status != SMW_STATUS_OK) {
		status = SMW_STATUS_SYNTAX_ERROR;
        printf("Certificate reading error %d\n", smw_status);
		goto exit;
	}

	printf("Certificate is 0x");
	for (int i = 0; i < smw_dev_attest_args.certificate_length; i++)
		printf("%02X", cert_buf[i]);
	printf("\n");

    unsigned char* dev_attest_data_filename = "dev_attest_data.bin";
	create_file(dev_attest_data_filename, cert_buf, smw_dev_attest_args.certificate_length);

    printf("Device Attestation Data written to %s\n", dev_attest_data_filename);


exit:
	return status;
}
