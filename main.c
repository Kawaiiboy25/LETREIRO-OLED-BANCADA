//DISPLAY O_LED DA BANCADA//

#include "ssd1306.h"		//HEADER DO DISPLAY O_LED
#include "ssd1306_fonts.h" // HEADER DAS FONTES PARA O DISPLAY O_LED
#include "main.h"		//Inclui a biblioteca Hall do STM32 + define compatibilidade para C++
#include <stdlib.h> // Para rand()

// Determina que I2C n° 1 será portador de comunicação I2C
I2C_HandleTypeDef hi2c1;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void); // chama a função de configuração do clock definida no MX
static void MX_GPIO_Init(void); // Chama a função de configuração do clock definida no MX
static void MX_I2C1_Init(void); // Chama a função de configuração do I2C1 definida no MX

//Define as strings que serão exibidas na tela
const char* messages[] =
{
		"THERE IS NO HOPE", "Hello World", "404 ERROR","SEM OS","SEM DEFEITO"
};

#define MSG_COUNT (sizeof(messages) / sizeof(messages[0])) //contagem da quantidade de mensagens//
					                         //tamanho total da array/tamanho da primeira string
int main(void)
{

  // Veriáveis do main (user)
  int x_pos = 128;
  int msg_idx = 0;
  int n = 0;
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();


  /* Configure the system clock */
  SystemClock_Config();
  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();

  // --- OLED INITIALIZATION ---
  ssd1306_Init();
  ssd1306_SetCursor(10, 10);
  ssd1306_WriteString("VINI R.F.", Font_11x18, 1);
  ssd1306_SetCursor(10, 30);
  ssd1306_WriteString("TECNICO JR.", Font_11x18, 1);
  // Transfere o código do buffer para o display
  ssd1306_UpdateScreen();

  while (1)
    {
      // Limpa o buffer do efeito de estática
      ssd1306_Fill(Black);

      // Desenha na tela 300 pixeis aleatoriamente criando efeito de ruído
      for (int i = 0; i < 300; i++)
      {
          uint8_t x = rand() % 128;
          uint8_t y = rand() % 64;
          ssd1306_DrawPixel(x, y, White);
      }
      // O texto aparece por 900ms e some por 100ms
      if ((HAL_GetTick() % 1000) < 900)
      {
          ssd1306_SetCursor(10, 10);
          ssd1306_WriteString("VINI R.F.", Font_11x18, White);
          ssd1306_SetCursor(10, 30);
          ssd1306_WriteString("TECNICO JR.", Font_11x18, White);
      }
      //imprime letreiro animado
	  ssd1306_SetCursor(x_pos, 52);
	  ssd1306_WriteString((char*)messages[msg_idx], Font_7x10, White);
	  //Caso Letreiro não tenha chegado à borda e esteja configurado para decremento
		if(x_pos != 0 && n == 0)
		{
			x_pos -= 2;
		}
		else
		{
			//Realiza incremento caso não tenha chegado à borda esquerda
			n = 1;
			x_pos += 2;
			//Caso Chegue à borda direita,configura para decremento
			if(x_pos >=128)
			{
				n = 0;
				//Escolhe nova string aleatória
				msg_idx = rand() % MSG_COUNT;
			}
		}
			  ssd1306_UpdateScreen();
			  // Atraso para controlar a "velocidade" da estática
			  HAL_Delay(30);
    }
}












//MCU CONFIG

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{
  /* USER CODE BEGIN I2C1_Init 0 */
  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */
  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */
  /* USER CODE END I2C1_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
