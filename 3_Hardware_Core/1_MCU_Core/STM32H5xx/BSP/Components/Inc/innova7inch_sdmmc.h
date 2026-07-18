#ifndef INNOVA7INCH_SDMMC_H
#define INNOVA7INCH_SDMMC_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32h5xx_hal.h"

/* Transfer mode: 0 = polling, 1 = interrupt, 2 = DMA */
#define USE_SDMMC_TRANSFER_MODE         2

/* Board storage on SDMMC1 is a microSD card only (STM32H563RGT6, LQFP64).
 * Set to 1 only on boards that also populate an eMMC; doing so additionally
 * requires HAL_MMC_MODULE_ENABLED in stm32h5xx_hal_conf.h. */
#define USE_SDMMC_EMMC                  0

typedef enum __enumStorageMemoryType
{
    MEMORY_TYPE_NONE,
    MEMORY_TYPE_SDCARD,
    MEMORY_TYPE_EMMC
} enumStorageMemoryType;

#define SDMMC_OK                        0x00
#define SDMMC_ERROR                     0x01
#define SDMMC_TIMEOUT                   0x02

#define SDMMC_TRANSFER_RESET            0x00
#define SDMMC_TRANSFER_ERROR            0x01
#define SDMMC_TRANSFER_TX_COMPLETE      0x02
#define SDMMC_TRANSFER_RX_COMPLETE      0x03

#define SDMMC_WRITE_TIMEOUT             0xFFFFFFFFU
#define SDMMC_READ_TIMEOUT              0xFFFFFFFFU
#define SDMMC_CHECK_STATUS_TIMEOUT      5 * 1000

uint8_t BSP_SDMMC_Init(void);

uint8_t BSP_SDMMC_Get_LogBlockInfo(uint32_t *LogBlockSize, uint32_t *LogBlockNbr);

uint8_t BSP_SDMMC_CheckCardStateWithTimeout(void);

uint8_t BSP_SDMMC_WriteBlocks(uint8_t *pData, uint32_t WriteAddr, uint32_t NumOfBlocks);
uint8_t BSP_SDMMC_ReadBlocks(uint8_t *pData, uint32_t ReadAddr, uint32_t NumOfBlocks);

#ifdef __cplusplus
}
#endif

#endif
