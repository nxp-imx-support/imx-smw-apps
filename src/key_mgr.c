#include <stdio.h>

#include "key_mgr.h"

#define KEY_ID_NXP_DIE_ATTEST_AUTH_PRK     (0x7FFF8173UL)
#define ECCP384_PKEY_RAW_SIZE              (96) // 48(x) + 48 (y) coordinates

int get_die_attest_pub_key(void)
{
	int status = SMW_STATUS_OK;
	enum smw_status_code smw_status = SMW_STATUS_OPERATION_FAILURE;

	unsigned char pub_key_buff[ECCP384_PKEY_RAW_SIZE];

	struct smw_keypair_gen keypair = { 
		.public_data = pub_key_buff,
		.public_length = sizeof(pub_key_buff),
		.private_data = NULL,
		.private_length = 0
	};

	struct smw_keypair_buffer smw_key_buff = {
		.format_name = SMW_KEY_FORMAT_NAME_HEX,
		.gen = keypair
	};

	struct smw_key_descriptor smw_key_desc = {
		// .type_name = SMW_KEY_TYPE_NAME_NONE,
		// .type_name = SMW_KEY_TYPE_NAME_RAW,
		// .type_name = SMW_KEY_TYPE_NAME_SECP_R1,
		// .security_size = 384,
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
	if (smw_status != SMW_STATUS_OK) {
		status = SMW_STATUS_SYNTAX_ERROR;
        printf("Device Attest public key reading error %d\n", smw_status);
		goto exit;
	}

	printf("Device attestation public key is 0x");
	for (int i = 0; i < sizeof(pub_key_buff); i++)
		printf("%02X", pub_key_buff[i]);
	printf("\n");

	unsigned char* die_attest_pub_key_filename = "die_attest_pub_key.bin";
	create_file(die_attest_pub_key_filename, pub_key_buff, sizeof(pub_key_buff));

    printf("NXP DIE ATTEST Public Key written to %s\n", die_attest_pub_key_filename);


exit:
	return status;
}