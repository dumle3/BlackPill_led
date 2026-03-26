#include "stm32f4xx_hal.h"

// Простая задержка (из вашего рабочего кода)
void delay_ms(volatile uint32_t ms)
{
    for(volatile uint32_t i = 0; i < ms * 10/8 * 1000; i++);
}

int main(void)
{
    // 1. Включаем тактирование нужных периферийных блоков
    __HAL_RCC_GPIOA_CLK_ENABLE();   // Для PA0
    __HAL_RCC_TIM2_CLK_ENABLE();    // Для таймера TIM2
    
    // 2. Настраиваем PA0 как альтернативную функцию (TIM2_CH1)
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;        // Альтернативная функция
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;     // AF1 = TIM2 для PA0
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 3. Настраиваем таймер TIM2 для ШИМ
    TIM_HandleTypeDef htim2 = {0};
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 100 - 1;        // 100 МГц / 100 = 1 МГц
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 1000 - 1;          // 1 МГц / 1000 = 1 кГц
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&htim2);
    
    // 4. Настраиваем канал ШИМ
    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;                    // Начинаем с 0%
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1);
    
    // 5. Запускаем ШИМ
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    
    // 6. Переменные для эффекта дыхания
    double brightness = 1;
    double direction = 1.1;
    
    while (1)
    {
        // Устанавливаем яркость
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, brightness);
        
        // Меняем яркость
        brightness *= direction;
        
        if (brightness >= 999) {
            brightness = 999;
            direction = 0.9;
        } else if (brightness <= 1) {
            brightness = 1;
            direction = 1.1;
        }
        
        // Используем ВАШУ проверенную задержку
        delay_ms(20);  // Подберите значение для нужной скорости
    }
}