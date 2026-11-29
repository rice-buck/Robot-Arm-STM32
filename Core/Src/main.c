/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t rxData;              // Holds the incoming byte
uint8_t mg_low_angle = 90;
uint8_t mg_mid_angle = 90;
uint8_t mg_high_angle = 90;

uint8_t sg_low_angle = 90;
uint8_t sg_mid_angle = 90;
uint8_t sg_high_angle = 90;
//uint8_t rxBuffer[50];        // Optional: Stores a full string buffer
//uint8_t rxIndex = 0;         // Optional: Tracks position in the string
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//for printing to serial terminal
int __io_putchar(int ch){
  HAL_UART_Transmit(&huart2, (uint8_t*)&ch, 1, HAL_MAX_DELAY);
  return ch;
}


uint32_t Set_Servo_Angle(TIM_HandleTypeDef *timer, uint32_t CHANNEL, uint8_t angle){
			//ARR = 8400 - 1
			//CRR sets angle
			//convert angle to CRR
			//we know 0 degrees = 500usec and 180 = 2500usec
      //each tick is 2.38us 
			uint32_t pulse_length = 210 + (angle * (1050 - 210) / 180);
			__HAL_TIM_SET_COMPARE(timer, CHANNEL, pulse_length);

			return pulse_length;
		}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
   /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);

  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);

  HAL_UART_Receive_IT(&huart2, &rxData, 1);

  //set all angles to 90 degrees
  Set_Servo_Angle(&htim1, TIM_CHANNEL_1, mg_low_angle);
  Set_Servo_Angle(&htim1, TIM_CHANNEL_2, mg_mid_angle);
  Set_Servo_Angle(&htim1, TIM_CHANNEL_3, mg_high_angle);
  Set_Servo_Angle(&htim3, TIM_CHANNEL_1, sg_low_angle);
  Set_Servo_Angle(&htim3, TIM_CHANNEL_2, sg_mid_angle);
  Set_Servo_Angle(&htim3, TIM_CHANNEL_3, sg_high_angle);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    // Set_Servo_Angle(&htim1, TIM_CHANNEL_1, mg_low_angle);
    // Set_Servo_Angle(&htim1, TIM_CHANNEL_2, mg_mid_angle);
    // Set_Servo_Angle(&htim1, TIM_CHANNEL_3, mg_high_angle);
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    // Check if the interrupt came from the correct UART peripheral
    if (huart->Instance == USART2)
    {
    		// --- PROCESS YOUR COMMAND HERE ---
            // (e.g., if rxBuffer equals "LED_ON", turn on a pin)
    		switch (rxData) {

          uint32_t pulse_length_ticks;
          uint32_t pulse_length_us;

    			case 'z':
    				if(mg_low_angle >= 0 && mg_low_angle < 180)
    				{
    					pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_1, ++mg_low_angle);
              pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
    					printf("mg_low_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_low_angle, pulse_length_ticks, pulse_length_us);
    				}
    				break;

    			case 'x':
    				if(mg_low_angle > 0 && mg_low_angle <= 180)
    				{
    					pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_1, --mg_low_angle);
              pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
    					printf("mg_low_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_low_angle, pulse_length_ticks, pulse_length_us);
    				}
					break;

				case 'a':
					if(mg_mid_angle >= 0 && mg_mid_angle < 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_2, ++mg_mid_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("mg_mid_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_mid_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 's':
					if(mg_mid_angle > 0 && mg_mid_angle <= 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_2, --mg_mid_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("mg_mid_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_mid_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'q':
					if(mg_high_angle >= 0 && mg_high_angle < 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_3, ++mg_high_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("mg_high_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_high_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'w':
					if(mg_high_angle > 0 && mg_high_angle <= 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim1, TIM_CHANNEL_3, --mg_high_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("mg_high_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", mg_high_angle, pulse_length_ticks, pulse_length_us);
					}
					break;
				case 'n':
					if(sg_low_angle >= 0 && sg_low_angle < 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_1, ++sg_low_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_low_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", sg_low_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'm':
					if(sg_low_angle > 0 && sg_low_angle <= 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_1, --sg_low_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_low_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", sg_low_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'k':
					if(sg_mid_angle >= 0 && sg_mid_angle < 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_2, ++sg_mid_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_mid_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", sg_mid_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'l':
					if(sg_mid_angle > 0 && sg_mid_angle <= 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_2, --sg_mid_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_mid_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", sg_mid_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'o':
					if(sg_high_angle >= 0 && sg_high_angle < 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_3, ++sg_high_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_high_angle: %d  pulse_length: %lu    pulse_length_us: %lu\n", sg_high_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

				case 'p':
					if(sg_high_angle > 0 && sg_high_angle <= 180)
					{
						pulse_length_ticks = Set_Servo_Angle(&htim3, TIM_CHANNEL_3, --sg_high_angle);
            pulse_length_us = pulse_length_ticks * 2.38; // Convert ticks to microseconds
						printf("sg_high_angle: %d   pulse_length: %lu    pulse_length_us: %lu\n", sg_high_angle, pulse_length_ticks, pulse_length_us);
					}
					break;

        case 'h':
        //home all servos to 90 degrees
          Set_Servo_Angle(&htim1, TIM_CHANNEL_1, mg_low_angle = 90);
          Set_Servo_Angle(&htim1, TIM_CHANNEL_2, mg_mid_angle = 90);
          Set_Servo_Angle(&htim1, TIM_CHANNEL_3, mg_high_angle = 90);
          Set_Servo_Angle(&htim3, TIM_CHANNEL_1, sg_low_angle = 90);
          Set_Servo_Angle(&htim3, TIM_CHANNEL_2, sg_mid_angle = 90);
          Set_Servo_Angle(&htim3, TIM_CHANNEL_3, sg_high_angle = 90);
          printf("All servos homed to 90 degrees\n"); 
          
    		}
        

        // CRITICAL: Re-enable the interrupt so it listens for the NEXT character
        HAL_UART_Receive_IT(&huart2, &rxData, 1);
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
