#include "STM32H5xx.h"

/*==============================================================================
*                                 CONSTANTS
*=============================================================================*/

/*==============================================================================
*                                 GLOBAL VARIABLES
==============================================================================*/

/*==============================================================================
*                                 PROTOTYPES
==============================================================================*/
/* Private variables ---------------------------------------------------------*/ 
// enumbool    blBLEExist = eFALSE;
// enumbool    blWIFIInit = eFALSE;
// enumbool    blUSBInit = eFALSE;
// enumbool blInitRemain = eFALSE;

/* Private constants ---------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/   
// extern enumbool StorageMemory_FATFS_StartUp(void);
void SystemClock_Config(void);
void Error_Handler(void);

// enumbool StorageMemoryFormat(void)
// {
//     FRESULT res = FR_OK;
//     DIR dirs;
    
//     if (res == FR_OK)
//     {
//         res = f_mount(0, &FatFs);
//         if (res == FR_OK)
//         {
//             /*format the disk*/
//             res = f_mkfs(0,  // Drv
//                          1,  // 0=FDISK partition; 1=SFD partition
//                          0); // AllocSize
//         }
//         if (res == FR_OK)
//         {
//             /*check root folder to see if disk is already FAT*/
//             res = f_opendir(&dirs, STR_ROOT_DIRECTORY);
//         }
//     }
//     /*return status*/
//     if (res == FR_OK)
//     {
//         return eTRUE;
//     }
//     else
//     {
//         return eFALSE;
//     }      
// }

// enumbool StorageMemory_FATFS_StartUp(void)
// {
//     uint8_t bRetry = 3;
//     FRESULT res;
//     DIR dirs;
//     enumbool blStatus = eFALSE;
    
//     if (FATFS_LinkDriver(&SD_Driver, SDPath) == 0)
//     {
//         blStatus = eTRUE;
//     }
//     else
//     {

//     }
    
// RETRY_CHECK_FAT:
    
//     /* Register the file system object to the FatFs module */
//     if (blStatus)
//     {
//         if (f_mount(0, &FatFs) == FR_OK)
//         {
//             /*check root folder to see if disk is already FAT*/
//             res = f_opendir(&dirs, STR_ROOT_DIRECTORY);
//             if (res == FR_OK) 
//             {
//                 blStatus = eTRUE;
//             }
//             else if (res == FR_NO_FILESYSTEM)
//             {
//                 if (HasVBUS())
//                 {
//                     if (StorageMemoryFormat() == eTRUE)
//                     {
//                     }
//                 }
//                 else
//                 {
//                     Display_Storage_Error();
//                 }
//             }
//             else
//             {
//                 /*need retry to check*/
//                 if (bRetry)
//                 {
//                     bRetry--;
//                     /*unmount*/
//                     f_mount(0, NULL);
//                     DelayMsNop(7);
//                     goto RETRY_CHECK_FAT;
//                 }
//                 else
//                 {
//                     Display_Storage_Error();
//                 }
//             }
//         }
//     }
    
//     if (res == FR_OK) 
//     {       
//         /*set flag to return*/
//         blStatus = eTRUE;
//     }
//     else
//     {
        
//         blStatus = eFALSE;
//     }
    
//     return blStatus;
// }

// void StorageMemory_Init(void)
// {
//         /* --- SDCard --- */
//         // if (BSP_SDMMC_Init() != SDMMC_OK) Display_Storage_Error();
        
//         StorageMemory_FATFS_StartUp();
// }

void HardwareInit()
{                    
    
    __enable_irq();
    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();
    
    //HAL_InitTick(1);   
    /*------- Initialize free timer ---------*/
    // BSP_FreeTimer_Init();
    
    /* Initialize LED instance */
    // BSP_LED_Init();
    /*turn on Led */
    // LedControl(LED_ALL, ON); /*ON led on each start up to testing 3 LED*/
    
    /*----- Initialize hardware power --------*/
    // PowerInit();
    
    /* Initialize LCD instance */
	// LcdInitialize();
    
    
    /* Initialize eMMC instance */
    /* --- eMMC --- */
    // StorageMemory_Init();
    
    // //Keypad    
    // BSP_KeyBoardTimer_Init();
    // ButtonInit();
    
    // //Buzzer
    // BuzzerInit(); 
    
    // /** Enable instruction cache (default 2-ways set associative cache)
    // */
    // HAL_ICACHE_Enable();
    // HAL_ICACHE_Invalidate();
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /** Configure the main internal regulator output voltage
    */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);
    
    while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
    
    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    * Internal clock only (HSI 64 MHz), no external crystal/oscillator.
    * HSI 64 MHz / M(16) = 4 MHz -> x N(100) = 400 MHz VCO -> / P(2) = 200 MHz SYSCLK
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLL1_SOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 16;
    RCC_OscInitStruct.PLL.PLLN = 100;
    RCC_OscInitStruct.PLL.PLLP = 2;
    RCC_OscInitStruct.PLL.PLLQ = 2;
    RCC_OscInitStruct.PLL.PLLR = 2;
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1_VCIRANGE_1;
    RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1_VCORANGE_WIDE;
    RCC_OscInitStruct.PLL.PLLFRACN = 0;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    
    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
        |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
            |RCC_CLOCKTYPE_PCLK3;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;
    
    /* VOS0 @ 200 MHz -> 4 wait states */
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief  Executed on unrecoverable HAL init/config failure.
  *         Disables interrupts and halts so a fault is caught in debug.
  */
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

#define CHECK_TO_FORMAT_FATFS           1

#define CHECK_TO_UPGRADE_FOLDER         1
#define CHECK_TO_ROOT_SPECIAL_FILE      0
#define CHECK_TO_READ_DB_VERSION        0


// uint8_t workBuffer[_MAX_SS];
// char SDPath[4]; /* SD card logical drive path */
// FATFS SDFatFs;  /* File system object for SD card logical drive */

// #if (CHECK_TO_FORMAT_FATFS)
// static FRESULT FATFS_Format_Process(void)
// {           
//     FRESULT res;
//     DIR dirs;
	
// 	res = f_mkfs(0,    // Drv
// 				 1,    // 0=FDISK partition; 1=SFD partition
// 				 0); // AllocSize
// 	if( res == FR_OK )
// 	{
// 		f_mount(0, &SDFatFs);
// 	}
// 	else
// 	{
// 		f_mount(0, NULL);
// 	}
	
// 	return res;
// }
// #endif

// #if (CHECK_TO_UPGRADE_FOLDER)
// static void Check_Upgrade_Folder(void)
// {
//     FRESULT res;
//     DIR dirs;
//     FILINFO finfo;
//     FIL file;
    
//     memset(&dirs, 0x00, sizeof(DIR));
//     memset(&finfo, 0x00, sizeof(FILINFO));
    
// #if CHECK_TO_FORMAT_FATFS
// RETRY_CHECK_UPGRADE_FOLDER:
// #endif
//     // Check folder upgrade directory is exist
//     res = f_opendir(&dirs, STR_ROOT_UPGRADE_DIRECTORY);
//     if (res == FR_OK)
//     {
//         // Read folder upgrade directory entries
//         res = f_readdir(&dirs, &finfo);
//         if (res == FR_OK)
//         {
//             // Open existing file
//             res = f_open(&file, CHECK_TO_UPGRADE_FOLDER_DIRECTORY, FA_WRITE | FA_READ | FA_OPEN_EXISTING);
//             if (res == FR_OK)
//             {
//                 res = f_close(&file);
//             }
//             else
//             {
//                 // Create new file 
//                 res = f_open(&file, CHECK_TO_UPGRADE_FOLDER_DIRECTORY, FA_WRITE | FA_CREATE_ALWAYS);
//                 if (res == FR_OK)
//                 {
//                     res = f_close(&file);
//                     // Open again existing file
//                     res = f_open(&file, CHECK_TO_UPGRADE_FOLDER_DIRECTORY, FA_WRITE | FA_READ | FA_OPEN_EXISTING);
//                     if (res == FR_OK)
//                     {
//                         res = f_close(&file);
//                     }
//                     else
//                     {
// #if CHECK_TO_FORMAT_FATFS
//                         res = FATFS_Format_Process();
//                         if (res == FR_OK)
//                         {
//                             DelayMsNop(7);
//                             goto RETRY_CHECK_UPGRADE_FOLDER;
//                         }
// #endif
//                     }
//                 }
//                 else
//                 {
//                     res = f_close(&file);
//                 }
//             }
            
//             res = f_close(&dirs);
//         }
//         else
//         {
// #if CHECK_TO_FORMAT_FATFS
//             res = FATFS_Format_Process();
//             if (res == FR_OK)
//             {
//                 DelayMsNop(7);
//                 goto RETRY_CHECK_UPGRADE_FOLDER;
//             }
// #endif
//         }
//     }
//     else
//     {
//         res = f_mkdir(STR_ROOT_UPGRADE_DIRECTORY);
//         if (res == FR_OK)
//         {
//             // Check folder upgrade directory is exist
//             res = f_opendir(&dirs, STR_ROOT_UPGRADE_DIRECTORY);
//             if (res == FR_OK)
//             {
//                 // Read folder upgrade directory entries
//                 res = f_readdir(&dirs, &finfo);
//                 if (res == FR_OK)
//                 {
//                     res = f_close(&dirs);
//                 }
//                 else
//                 {
// #if CHECK_TO_FORMAT_FATFS
//                     res = FATFS_Format_Process();
//                     if (res == FR_OK)
//                     {
//                         DelayMsNop(7);
//                         goto RETRY_CHECK_UPGRADE_FOLDER;
//                     }
// #endif
//                 }
//             }
//             else
//             {
// #if CHECK_TO_FORMAT_FATFS
//                 res = FATFS_Format_Process();
//                 if (res == FR_OK)
//                 {
//                     DelayMsNop(7);
//                     goto RETRY_CHECK_UPGRADE_FOLDER;
//                 }
// #endif
//             }
//         }
//         else
//         {
// #if CHECK_TO_FORMAT_FATFS
//             res = FATFS_Format_Process();
//             if (res == FR_OK)
//             {
//                 DelayMsNop(7);
//                 goto RETRY_CHECK_UPGRADE_FOLDER;
//             }
// #endif
//         }
//     }
// }
// #endif

// /**
// * @brief  FATFS_StartUp
// * @param  None
// * @retval None
// */
// #ifdef __eMMC_USING_ 
// extern const Diskio_drvTypeDef  MMC_Driver;
// #endif
// static enumbool FATFS_StartUp(void)
// {
//     FRESULT res;
//     DIR dirs;
//     enumbool blStatus = eFALSE;
// #ifdef USING_SDCARD
//     if(FATFS_LinkDriver(&SD_Driver, SDPath) == 0)
//     {
//         blStatus = eTRUE;
//     }
// #endif
// #ifdef __eMMC_USING_ 
//     if(FATFS_LinkDriver(&MMC_Driver, SDPath) == 0)
//     {
//         blStatus = eTRUE;
//     }
// #endif
//     /* Register the file system object to the FatFs module */
//     if(blStatus)
//     {
//         if(f_mount(0,&SDFatFs) == FR_OK)
//         {
//             res = f_opendir (&dirs,STR_ROOT_DIRECTORY);
//             if (res == FR_OK) 
//             {
//                 blStatus = eTRUE;
//             }
// 			else if (res == FR_NO_FILESYSTEM)
// 			{
// #if (CHECK_TO_FORMAT_FATFS)
// 				res = FATFS_Format_Process();
// #endif
// 			}
//         }
//     }
    
// 	if (res == FR_OK) 
// 	{
//         /*set flag to return*/
//         blStatus = eTRUE;
//     }
	
// #if (CHECK_TO_UPGRADE_FOLDER)
// 	Check_Upgrade_Folder();
// #endif
	
//     return blStatus;
// }
