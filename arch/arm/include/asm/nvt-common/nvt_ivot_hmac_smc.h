#ifndef _HMAC_SMC_H
#define _HMAC_SMC_H

#define SMC_HMAC_MAKEFOURCC(ch0, ch1, ch2, ch3) ((UINT32)(UINT8)(ch0) | ((UINT32)(UINT8)(ch1) << 8) | ((UINT32)(UINT8)(ch2) << 16) | ((UINT32)(UINT8)(ch3) << 24))
#define SMC_HMAC_TAG         SMC_HMAC_MAKEFOURCC('H', 'M', 'A', 'C')

#include <asm/nvt-common/nvt_ivot_sha_smc.h>


typedef enum
{
    SMC_HMAC_KEY_NORMAL = 0,                     ///< Select Crypto engine from Descriptor 0 Key Field.
    SMC_HMAC_KEY_KM,                             ///< Select Crypto engine from Key Managament.
    SMC_HMAC_KEY_NUM,

} SMC_HMAC_KEY;

typedef enum _NVT_SMC_HMAC_OPERATION {
    NVT_SMC_HMAC_OPERATION_ALLOC,
    NVT_SMC_HMAC_OPERATION_INIT,
    NVT_SMC_HMAC_OPERATION_UPDATE,
    NVT_SMC_HMAC_OPERATION_FINAL,
    NVT_SMC_HMAC_OPERATION_FREE,
    NVT_SMC_HMAC_OPERATION_MAX
} NVT_SMC_HMAC_OPERATION;

typedef enum _NVT_SMC_HMAC_MODE {
    NVT_SMC_HMAC_MODE_HMAC_SHA1,
    NVT_SMC_HMAC_MODE_HMAC_SHA256,
    NVT_SMC_HMAC_MODE_MAX
} NVT_SMC_HMAC_MODE;

typedef struct _NVT_SMC_HMAC_DATA {
    unsigned int            tag;            //should be MAKEFOURCC('S', 'H', 'A', '1'), customer no need to set
    NVT_SMC_HMAC_MODE       hmac_mode;
    NVT_SMC_HMAC_OPERATION  operation;      //customer no need to set
    void                    *ctx;
    unsigned int            input_size;
    unsigned char           *input_data;
    unsigned char           *output_data;
    unsigned int            output_size;

    unsigned char           *key;
    unsigned int            key_len;
    int                     key_src;
    int                     otp_key_field;
    unsigned int            reserve[16];    //customer no need to set
} NVT_SMC_HMAC_DATA;                        //total size = 128bytes

int nvt_ivot_optee_hmac_operation(NVT_SMC_HMAC_DATA *sha_smc_data);

#endif /* _NVT_SHA_SMC_H */
