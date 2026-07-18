#include "innova7inch_sdmmc.h"

SD_HandleTypeDef strtSDHandle;
HAL_SD_CardInfoTypeDef strtSDCardInfo;

#if USE_SDMMC_EMMC
MMC_HandleTypeDef strtMMCHandle;
HAL_MMC_CardInfoTypeDef strtMMCCardInfo;
#endif

enumStorageMemoryType eStorageMemoryType = MEMORY_TYPE_NONE;

uint8_t bSDMMC_TransferStatus = SDMMC_TRANSFER_RESET;

void HAL_SD_TxCpltCallback(SD_HandleTypeDef *hsd)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_TX_COMPLETE;
}

void HAL_SD_RxCpltCallback(SD_HandleTypeDef *hsd)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_RX_COMPLETE;
}

void HAL_SD_ErrorCallback(SD_HandleTypeDef *hsd)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_ERROR;
}

#if USE_SDMMC_EMMC
void HAL_MMC_TxCpltCallback(MMC_HandleTypeDef *hmmc)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_TX_COMPLETE;
}

void HAL_MMC_RxCpltCallback(MMC_HandleTypeDef *hmmc)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_RX_COMPLETE;
}

void HAL_MMC_ErrorCallback(MMC_HandleTypeDef *hmmc)
{
    bSDMMC_TransferStatus = SDMMC_TRANSFER_ERROR;
}
#endif /* USE_SDMMC_EMMC */

void SDMMC1_IRQHandler(void);
void SDMMC1_IRQHandler(void)
{
#if USE_SDMMC_EMMC
    if (eStorageMemoryType == MEMORY_TYPE_EMMC)
    {
        HAL_MMC_IRQHandler(&strtMMCHandle);
    }
    else
#endif
    {
        HAL_SD_IRQHandler(&strtSDHandle);
    }
}

static void BSP_SDMMC_MspInit(enumStorageMemoryType eStorageMemoryType)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_SDMMC1_CLK_ENABLE();
    
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF12_SDMMC1;
    
#if defined(STM32H5E5xx)
    GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
#else
    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
#endif
    
#if USE_SDMMC_EMMC
    if (eStorageMemoryType == MEMORY_TYPE_EMMC)
    {
        //Reset
        EMMC_RST_GPIO_CLK_ENABLE();
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pin = EMMC_RST_PIN;
        HAL_GPIO_Init(EMMC_RST_PORT, &GPIO_InitStruct);

        HAL_GPIO_WritePin(EMMC_RST_PORT, EMMC_RST_PIN, GPIO_PIN_RESET);
        HAL_Delay(2);
        HAL_GPIO_WritePin(EMMC_RST_PORT, EMMC_RST_PIN, GPIO_PIN_SET);
    }
#else
    (void)eStorageMemoryType;
#endif /* USE_SDMMC_EMMC */

    HAL_NVIC_SetPriority(SDMMC1_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(SDMMC1_IRQn);
}

uint8_t BSP_SDMMC_Init(void)
{
    uint8_t sdmmc_state = SDMMC_OK;
    
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
    
#if defined(STM32H5E5xx)
    PeriphClkInitStruct.PLL2.PLL2M = 6;
#else /* STM32H563xx (HSE = 8 MHz): PLL2 ref = 8/2 = 4 MHz */
    PeriphClkInitStruct.PLL2.PLL2M = 2;
#endif
    PeriphClkInitStruct.PLL2.PLL2Source = RCC_PLL2_SOURCE_HSE;
    PeriphClkInitStruct.PLL2.PLL2N = 100;
    PeriphClkInitStruct.PLL2.PLL2P = 2; // PLL2P = 200 MHz
    PeriphClkInitStruct.PLL2.PLL2Q = 2; // PLL2Q = 200 MHz
    PeriphClkInitStruct.PLL2.PLL2R = 2; // PLL2R = 200 MHz
    PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2_VCIRANGE_2;
    PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2_VCORANGE_WIDE;
    PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
    PeriphClkInitStruct.PLL2.PLL2ClockOut = RCC_PLL2_DIVR;
    
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SDMMC1;
    PeriphClkInitStruct.Sdmmc1ClockSelection = RCC_SDMMC1CLKSOURCE_PLL2R;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
        sdmmc_state = SDMMC_ERROR;
    }
    
    eStorageMemoryType = MEMORY_TYPE_NONE;
    
    /////////////////////////////////////////////////////////////////////////
    
    BSP_SDMMC_MspInit(MEMORY_TYPE_SDCARD);
    
    strtSDHandle.Instance = SDMMC1;
    strtSDHandle.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
    strtSDHandle.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
    strtSDHandle.Init.BusWide = SDMMC_BUS_WIDE_4B;
    strtSDHandle.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_ENABLE;
    /* SDMMC High Speed Frequency (50Mhz max) for Peripheral CLK 200MHz*/
    strtSDHandle.Init.ClockDiv = SDMMC_HSpeed_CLK_DIV;
    
    if (HAL_SD_Init(&strtSDHandle) != HAL_OK)
    {
#if USE_SDMMC_EMMC
        BSP_SDMMC_MspInit(MEMORY_TYPE_EMMC);

        strtMMCHandle.Instance = SDMMC1;
        strtMMCHandle.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
        strtMMCHandle.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
        strtMMCHandle.Init.BusWide = SDMMC_BUS_WIDE_4B;
        strtMMCHandle.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_ENABLE;
        /* SDMMC High Speed Frequency (50Mhz max) for Peripheral CLK 200MHz*/
        strtMMCHandle.Init.ClockDiv = SDMMC_HSpeed_CLK_DIV;

        if (HAL_MMC_Init(&strtMMCHandle) != HAL_OK)
        {
            return SDMMC_ERROR;
        }
        else
        {
            HAL_MMC_GetCardInfo(&strtMMCHandle, &strtMMCCardInfo);

            eStorageMemoryType = MEMORY_TYPE_EMMC;

            return SDMMC_OK;
        }
#else
        return SDMMC_ERROR;
#endif /* USE_SDMMC_EMMC */
    }

    HAL_SD_GetCardInfo(&strtSDHandle, &strtSDCardInfo);
    
    eStorageMemoryType = MEMORY_TYPE_SDCARD;
    
    return SDMMC_OK;
}

uint8_t BSP_SDMMC_Get_LogBlockInfo(uint32_t *LogBlockSize, uint32_t *LogBlockNbr)
{
#if USE_SDMMC_EMMC
    if (eStorageMemoryType == MEMORY_TYPE_EMMC)
    {
        *LogBlockSize = strtMMCCardInfo.LogBlockSize;
        *LogBlockNbr = strtMMCCardInfo.LogBlockNbr;
    }
    else
#endif
    {
        *LogBlockSize = strtSDCardInfo.LogBlockSize;
        *LogBlockNbr = strtSDCardInfo.LogBlockNbr;
    }

    return SDMMC_OK;
}

static uint8_t BSP_SDMMC_CheckTransferStatusWithTimeout(uint8_t bSDMMC_TransferStatusFlag)
{
    uint32_t timer = HAL_GetTick();
    
    while (HAL_GetTick() - timer < SDMMC_CHECK_STATUS_TIMEOUT)
    {
        if (bSDMMC_TransferStatus == bSDMMC_TransferStatusFlag)
        {
            bSDMMC_TransferStatus = SDMMC_TRANSFER_RESET;
            return SDMMC_OK;
        }
    }
    
    return SDMMC_TIMEOUT;
}

uint8_t BSP_SDMMC_CheckCardStateWithTimeout(void)
{
    uint32_t timer = HAL_GetTick();
    
    while (HAL_GetTick() - timer < SDMMC_CHECK_STATUS_TIMEOUT)
    {
#if USE_SDMMC_EMMC
        if (eStorageMemoryType == MEMORY_TYPE_EMMC)
        {
            if (HAL_MMC_GetCardState(&strtMMCHandle) == HAL_MMC_CARD_TRANSFER)
            {
                return SDMMC_OK;
            }
        }
        else
#endif
        {
            if (HAL_SD_GetCardState(&strtSDHandle) == HAL_SD_CARD_TRANSFER)
            {
                return SDMMC_OK;
            }
        }
    }
    
    return SDMMC_TIMEOUT;
}

uint8_t BSP_SDMMC_WriteBlocks(uint8_t *pData, uint32_t WriteAddr, uint32_t NumOfBlocks)
{
RETRY_SDMMC_WRITE:
    uint8_t blStatus = SDMMC_ERROR;

#if USE_SDMMC_EMMC
    if (eStorageMemoryType == MEMORY_TYPE_EMMC)
    {
#if (USE_SDMMC_TRANSFER_MODE == 0)
        if (HAL_MMC_WriteBlocks(&strtMMCHandle, (uint8_t *)pData, WriteAddr, NumOfBlocks, SDMMC_WRITE_TIMEOUT) == HAL_OK)
        {
            blStatus = SDMMC_OK;
        }
#elif (USE_SDMMC_TRANSFER_MODE == 1)
        if (HAL_MMC_WriteBlocks_IT(&strtMMCHandle, (uint8_t *)pData, WriteAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_TX_COMPLETE);
        }
#elif (USE_SDMMC_TRANSFER_MODE == 2)
        if (HAL_MMC_WriteBlocks_DMA(&strtMMCHandle, (uint8_t *)pData, WriteAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_TX_COMPLETE);
        }
#endif
    }
    else
#endif /* USE_SDMMC_EMMC */
    {
#if (USE_SDMMC_TRANSFER_MODE == 0)
        if (HAL_SD_WriteBlocks(&strtSDHandle, pData, WriteAddr, NumOfBlocks, SDMMC_WRITE_TIMEOUT) == HAL_OK)
        {
            blStatus = SDMMC_OK;
        }
#elif (USE_SDMMC_TRANSFER_MODE == 1)
        if (HAL_SD_WriteBlocks_IT(&strtSDHandle, pData, WriteAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_TX_COMPLETE);
        }
#elif (USE_SDMMC_TRANSFER_MODE == 2)
        if (HAL_SD_WriteBlocks_DMA(&strtSDHandle, pData, WriteAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_TX_COMPLETE);
        }
#endif
    }
    
    if (blStatus == SDMMC_OK)
    {
        return SDMMC_OK;
    }
    else
    {
        goto RETRY_SDMMC_WRITE;
    }
    
    return SDMMC_ERROR;
}

uint8_t BSP_SDMMC_ReadBlocks(uint8_t *pData, uint32_t ReadAddr, uint32_t NumOfBlocks)
{
RETRY_SDMMC_READ:
    uint8_t blStatus = SDMMC_ERROR;

#if USE_SDMMC_EMMC
    if (eStorageMemoryType == MEMORY_TYPE_EMMC)
    {
#if (USE_SDMMC_TRANSFER_MODE == 0)
        if (HAL_MMC_ReadBlocks(&strtMMCHandle, pData, ReadAddr, NumOfBlocks, SDMMC_READ_TIMEOUT) == HAL_OK)
        {
            blStatus = SDMMC_OK;
        }
#elif (USE_SDMMC_TRANSFER_MODE == 1)
        if (HAL_MMC_ReadBlocks_IT(&strtMMCHandle, pData, ReadAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_RX_COMPLETE);
        }
#elif (USE_SDMMC_TRANSFER_MODE == 2)
        if (HAL_MMC_ReadBlocks_DMA(&strtMMCHandle, pData, ReadAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_RX_COMPLETE);
        }
#endif
    }
    else
#endif /* USE_SDMMC_EMMC */
    {
#if (USE_SDMMC_TRANSFER_MODE == 0)
        if (HAL_SD_ReadBlocks(&strtSDHandle, (uint8_t *)pData, ReadAddr, NumOfBlocks, SDMMC_WRITE_TIMEOUT) == HAL_OK)
        {
            blStatus = SDMMC_OK;
        }
#elif (USE_SDMMC_TRANSFER_MODE == 1)
        if (HAL_SD_ReadBlocks_IT(&strtSDHandle, (uint8_t *)pData, ReadAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_RX_COMPLETE);
        }
#elif (USE_SDMMC_TRANSFER_MODE == 2)
        if (HAL_SD_ReadBlocks_DMA(&strtSDHandle, (uint8_t *)pData, ReadAddr, NumOfBlocks) == HAL_OK)
        {
            blStatus = BSP_SDMMC_CheckTransferStatusWithTimeout(SDMMC_TRANSFER_RX_COMPLETE);
        }
#endif
    }

    if (blStatus == SDMMC_OK)
    {
        return SDMMC_OK;
    }
    else
    {
        goto RETRY_SDMMC_READ;
    }
    
    return SDMMC_ERROR;
}
