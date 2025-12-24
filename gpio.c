#include "gpio.h"
GPIO_TypeDef * GPIO_ARR[] =
       {(GPIO_TypeDef *)GPIOA_BASE,(GPIO_TypeDef *)GPIOB_BASE,
		(GPIO_TypeDef *)GPIOC_BASE,(GPIO_TypeDef *)GPIOD_BASE,
		(GPIO_TypeDef *)GPIOE_BASE,(GPIO_TypeDef *)GPIOH_BASE};
IRQn_Type table_irq_exti[7] = {EXTI0_IRQn, EXTI1_IRQn, EXTI2_IRQn,
		EXTI3_IRQn, EXTI4_IRQn, EXTI9_5_IRQn, EXTI15_10_IRQn};


void gpio_get_port_pin(uint16_t port_pin,uint8_t* port,uint8_t* pin);


void gpio_init(uint16_t port_pin, uint8_t dir, uint8_t state)
{
	GPIO_TypeDef *gpio_ptr;    
	uint8_t port,pin;    
	uint32_t temp;       
	
	gpio_get_port_pin(port_pin,&port,&pin);
	
	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];


	RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOAEN<<(port * 1u));


	temp = gpio_ptr->MODER;
	temp &= ~(GPIO_MODER_MODE0 << (pin * 2u));

	if(dir == 1)  
	{
		temp |= (GPIO_OUTPUT << (pin * 2u));
		gpio_ptr->MODER = temp;
		gpio_set(port_pin,state);   
	}
	else  
	{
		temp |= (GPIO_INPUT << (pin * 2u));
		gpio_ptr->MODER = temp;
	}
}


void gpio_set(uint16_t port_pin, uint8_t state)
{

	GPIO_TypeDef *gpio_ptr;    
	uint8_t port,pin;        
	gpio_get_port_pin(port_pin,&port,&pin);
	
	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];

	
	if(1 == state)    
		gpio_ptr->BSRR = (uint32_t)(1u<<pin);
	else              
		gpio_ptr->BRR = (uint32_t)(1u<<pin);
}

uint8_t gpio_get(uint16_t port_pin)
{

	GPIO_TypeDef *gpio_ptr;    
	uint8_t port,pin;        
	uint32_t temp;
	uint8_t value;
	
	gpio_get_port_pin(port_pin,&port,&pin);
	
	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];

	temp = gpio_ptr->MODER;

	if( (temp & (2u<<(pin*2)))>>(pin*2) == 1u )
	{

		temp = gpio_ptr->ODR;
		if((temp & (1u<<pin)) != 0x00u)
			value = 1;
		else
			value = 0;
	}
	else                                      
	{

		temp = gpio_ptr->IDR;
		if((temp & (1u<<pin)) != 0x00u)
			value = 1;
		else
			value = 0;
	}

	return value;
}

void gpio_reverse(uint16_t port_pin)
{

	GPIO_TypeDef *gpio_ptr;    
	uint8_t port,pin;        
	gpio_get_port_pin(port_pin,&port,&pin);
	
	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];

	if ((gpio_ptr->ODR & (1u<<pin)) != 0x00u)

		gpio_ptr->BRR = (uint32_t)(1u<<pin);
	else

		gpio_ptr->BSRR = (uint32_t)(1u<<pin);
}


void gpio_pull(uint16_t port_pin, uint8_t pullselect)
{
	GPIO_TypeDef *gpio_ptr;   
	uint8_t port,pin;    
	gpio_get_port_pin(port_pin,&port,&pin);

	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];


	gpio_ptr->OSPEEDR |= (uint32_t)(HIGH_SPEED << (pin * 2u));

	if(1 == pullselect)

		gpio_ptr->PUPDR |= (uint32_t)(PULL_UP << (pin * 2u));
	else

		gpio_ptr->PUPDR |= (uint32_t)(PULL_DOWN << (pin * 2u));
}

void gpio_enable_int(uint16_t port_pin,uint8_t irqtype)
{
	uint8_t port,pin;   
	uint32_t temp;       
	
	gpio_get_port_pin(port_pin,&port,&pin);

	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

	temp = SYSCFG->EXTICR[pin >> 2u];
	temp &= ~(0x0FuL << (4u * (pin & 0x03u)));
	temp |= (port << (4u * (pin & 0x03u)));
	SYSCFG->EXTICR[pin >> 2u] = temp;

	EXTI->IMR1 |= (uint32_t)(1u<<pin);

	if(RISING_EDGE == irqtype || DOUBLE_EDGE == irqtype)
		EXTI->RTSR1 |= (uint32_t)(1u<<pin);

	if(FALLING_EDGE == irqtype || DOUBLE_EDGE == irqtype)
		EXTI->FTSR1 |= (uint32_t)(1u<<pin);

	if(pin >= 0 && pin <= 4)

		NVIC_EnableIRQ(table_irq_exti[pin]);
	else if(pin >= 5 && pin <= 9)

		NVIC_EnableIRQ(table_irq_exti[5]);
	else

		NVIC_EnableIRQ(table_irq_exti[6]);
}

void gpio_disable_int(uint16_t port_pin)
{
	uint8_t port,pin;    
	gpio_get_port_pin(port_pin,&port,&pin);

	RCC->APB2ENR &= ~RCC_APB2ENR_SYSCFGEN;

	SYSCFG->EXTICR[pin >> 2u] &= ~(0x0FuL << (4u * (pin & 0x03u)));

	EXTI->IMR1 &= (uint32_t)~(1u<<pin);

	EXTI->RTSR1 &= (uint32_t)~(1u<<pin);
	EXTI->FTSR1 &= (uint32_t)~(1u<<pin);

	if(pin >= 0 && pin <= 4)

		NVIC_DisableIRQ(table_irq_exti[pin]);
	else if(pin >= 5 && pin <= 9)

		NVIC_DisableIRQ(table_irq_exti[5]);
	else

		NVIC_DisableIRQ(table_irq_exti[6]);

}

void gpio_drive_strength(uint16_t port_pin, uint8_t control)
{
	GPIO_TypeDef *gpio_ptr;    
	uint8_t port,pin;   

	gpio_get_port_pin(port_pin,&port,&pin);

	if(7 == port) 
		gpio_ptr = GPIO_ARR[port-2];
	else
		gpio_ptr = GPIO_ARR[port];

	gpio_ptr->OSPEEDR |= (uint32_t)(control << (pin * 2u));
}

void gpio_clear_int(uint16_t port_pin)
{
	uint8_t port,pin;   
	gpio_get_port_pin(port_pin,&port,&pin);

	EXTI->PR1 |= (1u << pin);
}

void gpio_clear_allint(void)
{
	EXTI->PR1 |= 0xFFFF;//pin¿ÉÈ¡0-15
}


void gpio_get_port_pin(uint16_t port_pin,uint8_t* port,uint8_t* pin)
{
	*port = (port_pin>>8);
	*pin = port_pin;
}
