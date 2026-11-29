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
uint32_t home_pos = 1500; // Home angle for all servos (in microseconds)

uint32_t mg_low_pos = 0;
uint32_t mg_mid_pos = 0;
uint32_t mg_high_pos = 0;

uint32_t sg_low_pos = 0;
uint32_t sg_mid_pos = 0;
uint32_t sg_high_pos = 0;

uint8_t rx_byte;
volatile uint8_t key_pressed = 0;
uint32_t joint_channel_selected = 0; // Variable to track the selected joint
TIM_HandleTypeDef *selected_joint_timer = NULL; // Variable to track the selected timer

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


uint32_t Set_Servo_Angle(TIM_HandleTypeDef *timer, uint32_t CHANNEL, uint32_t useconds){
			//0 degrees = 500usec and 180 = 2500usec
      //each tick is 1us 
			__HAL_TIM_SET_COMPARE(timer, CHANNEL, useconds);

			return useconds;
		}

void home_all_servos() {
    Set_Servo_Angle(&htim1, TIM_CHANNEL_1, home_pos);
    Set_Servo_Angle(&htim1, TIM_CHANNEL_2, home_pos);
    Set_Servo_Angle(&htim1, TIM_CHANNEL_3, home_pos);
    Set_Servo_Angle(&htim3, TIM_CHANNEL_1, home_pos);
    Set_Servo_Angle(&htim3, TIM_CHANNEL_2, home_pos);
    Set_Servo_Angle(&htim3, TIM_CHANNEL_3, home_pos);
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

  HAL_UART_Receive_IT(&huart2, &rx_byte, 1);

  //set all angles to 90 degrees
  home_all_servos();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    mg_low_pos = __HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_1);
    mg_mid_pos = __HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_2);
    mg_high_pos = __HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_3);

    sg_low_pos = __HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_1);
    sg_mid_pos = __HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_2);
    sg_high_pos = __HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_3);
    
  if (key_pressed)
      {
          key_pressed = 0; // Reset flag

            //key 1-6 to select joint
            //w/s to increase/decrease angle +10/-10us
            //e/d to increase/decrease angle +1/-1us
            //c to center all servos to home position
            //p print current angles of all servos

          switch (rx_byte)
          {
            case '1':
                // Select joint 1
                joint_channel_selected = TIM_CHANNEL_1;
                selected_joint_timer = &htim1;
                printf("Selected joint 1\n");
                break;
            case '2':
                // Select joint 2
                joint_channel_selected = TIM_CHANNEL_2;
                selected_joint_timer = &htim1;
                printf("Selected joint 2\n");
                break;
            case '3':
                // Select joint 3
                joint_channel_selected = TIM_CHANNEL_3;
                selected_joint_timer = &htim1;
                printf("Selected joint 3\n");
                break;
            case '4':
                // Select joint 4
                joint_channel_selected = TIM_CHANNEL_1;
                selected_joint_timer = &htim1;
                printf("Selected joint 4\n");
                break;
            case '5':
                // Select joint 5
                joint_channel_selected = TIM_CHANNEL_2;
                selected_joint_timer = &htim3;
                printf("Selected joint 5\n");
                break;
            case '6':
                // Select joint 6
                joint_channel_selected = TIM_CHANNEL_3;
                selected_joint_timer = &htim3;
                printf("Selected joint 6\n");
                break;
            case 'w':
                // Increase angle by 10us
                if (selected_joint_timer != NULL) {
                    Set_Servo_Angle(selected_joint_timer, joint_channel_selected, current_angle += 10);
                    printf("Increased angle by 10us\n");
                }
                break;
            case 's':
                // Decrease angle by 10us 
                if (selected_joint_timer != NULL) {

                      Set_Servo_Angle(selected_joint_timer, joint_channel_selected, current_angle -= 10);
                      printf("Decreased angle by 10us\n");
                  }
                break;
            case 'e':
                // Increase angle by 1us
                if (selected_joint_timer != NULL) {
                    Set_Servo_Angle(selected_joint_timer, joint_channel_selected, current_angle += 1);
                    printf("Increased angle by 1us\n");
                }
                break;
            case 'd':
                // Decrease angle by 1us
                if (selected_joint_timer != NULL) {
                    Set_Servo_Angle(selected_joint_timer, joint_channel_selected, current_angle -= 1);
                    printf("Decreased angle by 1us\n");
                }
                break;
            case 'c':
                // Center all servos to home position 
                home_all_servos();
                printf("Centered all servos to home position\n");
                break;
            case 'p':
                // Print current angles of all servos
                printf("Current angles:\n");
                printf("Joint 1: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_1));
                printf("Joint 2: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_2));
                printf("Joint 3: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_3));
                printf("Joint 4: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_1));
                printf("Joint 5: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_2));
                printf("Joint 6: %lu us\n", (unsigned long)__HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_3));
          }
      }
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END WHILE */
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
    if (huart->Instance == USART2) // Verify which UART triggered
    {
        key_pressed = 1; // Notify main loop
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1); // Re-arm for next byte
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
