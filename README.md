This is the code for the main.c file used to initialize in STM32 CubeIDE
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <math.h>

// --- REQUIRED ---
#include "bat_mon.h"
#include "ADS7953SDBT.h"
/* #include "flash_memory.h" */

// --- COMMENTED OUT UNNECESSARY ---
/*
#include "MPU_sensor.h"
#include "Mag_sensor.h"
*/
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define FLASH_ID_STORAGE_ADDR 0x0000A000
#define TOTAL_SAMPLES         60

#define BAT_DATA_BASE         0x0000B000
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

SPI_HandleTypeDef hspi2;
SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi5;

UART_HandleTypeDef huart7;

/* USER CODE BEGIN PV */
BAT_ProcessedData battery_data;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_UART7_Init(void);
static void MX_SPI3_Init(void);
static void MX_SPI2_Init(void);
static void MX_ADC1_Init(void);
static void MX_SPI5_Init(void);
/* USER CODE BEGIN PFP */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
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
  MX_UART7_Init();
  MX_SPI3_Init();
  MX_SPI2_Init();
  MX_ADC1_Init();
  MX_SPI5_Init();
  /* USER CODE BEGIN 2 */
  char uart_buf[120];

  HAL_Delay(100);

  sprintf(uart_buf, "\r\nNXT GEN CUBUS - Battery Monitor Started\r\n");
  HAL_UART_Transmit(&huart7, (uint8_t*)uart_buf, strlen(uart_buf), HAL_MAX_DELAY);

  /* =================================================================
   * EXTERNAL ADC INIT (Commented out)
   * =================================================================
   */
  /* ADC1_Enable(); */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      // Read battery voltage using the driver
      BAT_MON_Read(&hadc1, &battery_data);

      // Print to Script Communicator
      sprintf(uart_buf, "BAT Raw (CH5): %u | Calculated Battery: %.2f V\r\n",
              battery_data.raw_val, battery_data.voltage);
      HAL_UART_Transmit(&huart7, (uint8_t*)uart_buf, strlen(uart_buf), HAL_MAX_DELAY);

      HAL_Delay(1000);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}
