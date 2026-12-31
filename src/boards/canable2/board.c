/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : board.c
  * @brief          : Clock and option byte setup of the board
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
#include "board.h"
#include "main.h"

static void SystemClock_Config(void);
static void OptionByte_Config(void);

// Set up the system clock and the option bytes. Called right after HAL_Init().
void board_init(void)
{
  SystemClock_Config();
  OptionByte_Config();
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
static void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  RCC_CRSInitTypeDef RCC_CRSInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Disable the internal pull-down in Dead Battery pins of UCPD peripheral
  */
  HAL_PWREx_DisableUCPDDeadBattery();

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  * PLL VCO = HSI 16 MHz / 4 * 80 = 320 MHz
  * SYSCLK = PLLR = 160 MHz, FDCAN = PLLQ = 80 MHz
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_HSI48;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 80;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV4;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the peripherals clocks
  */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USB;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_HSI48;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configures CRS
  */
  __HAL_RCC_CRS_CLK_ENABLE();
  RCC_CRSInitStruct.Prescaler = RCC_CRS_SYNC_DIV1;
  RCC_CRSInitStruct.Source = RCC_CRS_SYNC_SOURCE_USB;
  RCC_CRSInitStruct.Polarity = RCC_CRS_SYNC_POLARITY_RISING;
  RCC_CRSInitStruct.ReloadValue = __HAL_RCC_CRS_RELOADVALUE_CALCULATE(48000000, 1000);
  RCC_CRSInitStruct.ErrorLimitValue = 34;
  RCC_CRSInitStruct.HSI48CalibrationValue = 32;
  HAL_RCCEx_CRSConfig(&RCC_CRSInitStruct);

  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

// Configure option bytes: set BoR level to 4 (2.8v)
static void OptionByte_Config(void)
{
  // Set BoR level to 4
  // This eliminates an issue where poor quality USB hubs
  // that provide low voltage before switching the 5v supply on
  // which was causing PoR issues where the microcontroller
  // would enter boot mode incorrectly.

  // Get option bytes
  FLASH_OBProgramInitTypeDef config = {0};
  HAL_FLASHEx_OBGetConfig(&config);

  // If BoR is already at level 4, then don't bother doing anything
  if ((config.USERConfig & FLASH_OPTR_BOR_LEV_Msk) == OB_BOR_LEVEL_4)
    return;

  // Unlock flash
  if (HAL_FLASH_Unlock() != HAL_OK)
    return;

  // Unlock option bytes
  if (HAL_FLASH_OB_Unlock() != HAL_OK)
  {
    HAL_FLASH_Lock();
    return;
  }

  FLASH_OBProgramInitTypeDef progval = {0};

  // Update the user option byte
  progval.OptionType = OPTIONBYTE_USER;
  progval.USERType = OB_USER_BOR_LEV;
  progval.USERConfig = OB_BOR_LEVEL_4; // 2.8v for level 4

  // Program the option bytes
  HAL_FLASHEx_OBProgram(&progval);

  // Lock flash / option bytes
  HAL_FLASH_OB_Lock();
  HAL_FLASH_Lock();

  // Note: option byte update will take effect on the next power cycle
}
