#include "spi.h"
SPI_TypeDef *SPI_ARR[] = {(SPI_TypeDef*)SPI1_BASE, (SPI_TypeDef*)SPI2_BASE, (SPI_TypeDef*)SPI3_BASE};
IRQn_Type table_irq_spi[3] = {SPI1_IRQn, SPI2_IRQn, SPI3_IRQn};

void spi_init(uint8_t No,uint8_t MSTR,uint16_t BaudRate,uint8_t CPOL,uint8_t CPHA)
{
	uint32_t temp = 0x00;
	uint16_t Freq_div;
	uint8_t BaudRate_Mode;
	if(No<SPI_1||No>SPI_3)   No=SPI_1;
	switch(No)
    {
    case SPI_1:
		RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
		RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
		GPIOA->MODER &= ~(GPIO_MODER_MODE5|GPIO_MODER_MODE6|GPIO_MODER_MODE7|GPIO_MODER_MODE15);
		GPIOA->MODER |= (GPIO_MODER_MODE5_1|GPIO_MODER_MODE6_1|GPIO_MODER_MODE7_1|GPIO_MODER_MODE15_1);
		GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL5|GPIO_AFRL_AFSEL6|GPIO_AFRL_AFSEL7);
		GPIOA->AFR[0] |= ((GPIO_AFRL_AFSEL5_0 | GPIO_AFRL_AFSEL5_2) | (GPIO_AFRL_AFSEL6_0 | GPIO_AFRL_AFSEL6_2) | (GPIO_AFRL_AFSEL7_0 | GPIO_AFRL_AFSEL7_2));
		GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL15;
		GPIOA->AFR[1] |= (GPIO_AFRH_AFSEL15_0 | GPIO_AFRH_AFSEL15_2);
		GPIOA->OSPEEDR |= 0xc000fc00;
		break;
    case SPI_2:
    	RCC->APB1ENR1 |= RCC_APB1ENR1_SPI2EN;
    	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
    	GPIOB->MODER &= ~(GPIO_MODER_MODE12|GPIO_MODER_MODE13|GPIO_MODER_MODE14|GPIO_MODER_MODE15);
    	GPIOB->MODER |= (GPIO_MODER_MODE12_1|GPIO_MODER_MODE13_1|GPIO_MODER_MODE14_1|GPIO_MODER_MODE15_1);
    	GPIOB->AFR[1] &= ~(GPIO_AFRH_AFSEL12|GPIO_AFRH_AFSEL13|GPIO_AFRH_AFSEL14|GPIO_AFRH_AFSEL15);
    	GPIOB->AFR[1] |= (GPIO_AFRH_AFSEL12_0 | GPIO_AFRH_AFSEL12_2)|(GPIO_AFRH_AFSEL13_0 | GPIO_AFRH_AFSEL13_2)|(GPIO_AFRH_AFSEL14_0 | GPIO_AFRH_AFSEL14_2)|(GPIO_AFRH_AFSEL15_0 | GPIO_AFRH_AFSEL15_2);
    	GPIOB->OSPEEDR |= 0xff000000;
    	break;
    case SPI_3:
    	break;
    default:
    	break;
    }

	SPI_ARR[No]->CR1 &= ~SPI_CR1_SPE;

	if(MSTR == 1)
	{
		temp |= SPI_CR1_MSTR;
		temp |= SPI_CR1_SSI|SPI_CR1_SSM;
	}
	else
	{
		temp &= ~SPI_CR1_MSTR;
		temp |= SPI_CR1_SSM;
		temp &= ~SPI_CR1_SSI;
	}

	if(CPOL == 1)
		temp |= SPI_CR1_CPOL;
	else
		temp &= ~SPI_CR1_CPOL;

	if(CPHA == 1)
		temp |= SPI_CR1_CPHA;
	else
		temp &= ~SPI_CR1_CPHA;

    Freq_div = SystemCoreClock/1000/BaudRate;
    BaudRate_Mode = 0;
    while(Freq_div/2 >= 2)
    {
    	BaudRate_Mode++;
    	Freq_div = Freq_div/2;
    }
    temp |= (BaudRate_Mode<<3);

	SPI_ARR[No]->CR1 |= temp;
	temp = 0x00;
	temp |= SPI_CR2_DS;
	SPI_ARR[No]->CR2 |= temp;
	SPI_ARR[No]->CR1 |= SPI_CR1_SPE;

}

uint8_t spi_send1(uint8_t No,uint8_t data)
{
	if(No<SPI_1||No>SPI_3)   return 0;
	uint32_t i = 0;
	if ((SPI_ARR[No]->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
	{
	  SPI_ARR[No]->CR1 |= SPI_CR1_SPE;
	}
	while((SPI_ARR[No]->SR & SPI_SR_TXE) !=  SPI_SR_TXE)
	{
	  i++;
	  if(i>0xfffe) return 0;
	}
	SPI_ARR[No]->DR = data;
	i = 0;

	while((SPI_ARR[No]->SR & SPI_SR_RXNE) !=  SPI_SR_RXNE)
	{
	  i++;
	  if(i>0xfffe) return 0;
	}
	do{
		volatile uint32_t tmpreg_ovr = 0x00U;
		tmpreg_ovr = SPI_ARR[No]->DR;
		tmpreg_ovr = SPI_ARR[No]->SR;
		(void)tmpreg_ovr;
	} while(0U);

    return 1;
}

uint8_t spi_sendN(uint8_t No,uint8_t n,uint8_t data[])
{
	if(No<SPI_1||No>SPI_3)   return 0;
	uint32_t i;
    for (i = 0; i < n; i++)
    {
        if (!spi_send1(No, data[i]))
        {
            break;
        }
    }
    if(i<n)
        return 0;
    else
        return 1;
}

uint8_t spi_receive1(uint8_t No)
{
	if(No<SPI_1||No>SPI_3)   return 0xff;
	uint32_t i = 0;
	if ((SPI_ARR[No]->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
	{
	  SPI_ARR[No]->CR1 |= SPI_CR1_SPE;
	}

	while((SPI_ARR[No]->SR & SPI_SR_RXNE) !=  SPI_SR_RXNE)
	{
	  i++;
	  if(i>0xfffe) return 0xff;
	}
    return SPI_ARR[No]->DR;

}

uint8_t spi_receiveN(uint8_t No,uint8_t n,uint8_t data[])
{
	if(No<SPI_1||No>SPI_3)   return 0;
	uint32_t i;
    for (i = 0; i < n; i++)
    {
    	data[i] = spi_receive1(No);
        if (!data[i])
        {
            break;
        }
    }
    if(i<n)
        return 0;
    else
        return 1;
}

void spi_enable_re_int(uint8_t No)
{
	if(No<SPI_1||No>SPI_3)   return;
	SPI_ARR[No]->CR2 |= SPI_CR2_RXNEIE;
	NVIC_EnableIRQ(table_irq_spi[No]);
}

void spi_disable_re_int(uint8_t No)
{
	if(No<SPI_1||No>SPI_3)   return;
	SPI_ARR[No]->CR2 &= ~SPI_CR2_RXNEIE;
	NVIC_DisableIRQ(table_irq_spi[No]);
}