//Atribuições para decodificar o valor de números para os displays de 7 segmentos
#define zero  0b1111110
#define um  0b0110000
#define dois  0b1101101
#define tres  0b1111001
#define quatro 0b0110011
#define cinco  0b1011011
#define seis  0b1011111
#define sete  0b1110000
#define oito  0b1111111
#define nove  0b1110011

//Macros para os leds e o buzzer
#define buzzer GPIO_ODR_ODR_8;
#define detonador GPIO_ODR_ODR_10;
#define desarme GPIO_ODR_ODR_9;

#include "stm32f4xx.h"

//funções para uma melhor organização
void conversor(void);
void ativa(void);
void zerador(void);
void ajuda(void);

int tempo[]={5,9};
int display[]={cinco,nove};
int control[]={0b10,0b01};
int crt=0;
int valor=999;
int start=0;
int acelera=0;
int inicio=1;
int chave[]={0,0,0,0,0,0,0,0};
int safe[]={0,0,0,0,0,0,0,0};
int suffle=0;
int suffle1=0;

int main(void)
{
	//ativação dos clocks da placa
	RCC->AHB1ENR=0x87;
	//ativação dos timers
	RCC->APB2ENR|=RCC_APB2ENR_TIM9EN;
	RCC->APB2ENR|=RCC_APB2ENR_TIM10EN;
	RCC->APB2ENR|=RCC_APB2ENR_TIM11EN;

	//chaves ativação da bomba
	GPIOC->MODER&=~GPIO_MODER_MODER0;
	GPIOC->MODER&=~GPIO_MODER_MODER0_0;

	GPIOC->MODER&=~GPIO_MODER_MODER1;
	GPIOC->MODER&=~GPIO_MODER_MODER1_0;

	GPIOC->MODER&=~GPIO_MODER_MODER2;
	GPIOC->MODER&=~GPIO_MODER_MODER2_0;

	GPIOC->MODER&=~GPIO_MODER_MODER3;
	GPIOC->MODER&=~GPIO_MODER_MODER3_0;

	GPIOC->MODER&=~GPIO_MODER_MODER4;
	GPIOC->MODER&=~GPIO_MODER_MODER4_0;

	GPIOC->MODER&=~GPIO_MODER_MODER5;
	GPIOC->MODER&=~GPIO_MODER_MODER5_0;

	GPIOC->MODER&=~GPIO_MODER_MODER6;
	GPIOC->MODER&=~GPIO_MODER_MODER6_0;

	GPIOC->MODER&=~GPIO_MODER_MODER7;
	GPIOC->MODER&=~GPIO_MODER_MODER7_0;

	GPIOC->MODER&=~GPIO_MODER_MODER8; //Buzzer
	GPIOC->MODER|=GPIO_MODER_MODER8_0;

	GPIOC->MODER&=~GPIO_MODER_MODER9;//Led verde, responsável por indicar se a chave do desarme está ao lado da chave acionada
	GPIOC->MODER|=GPIO_MODER_MODER9_0;

	GPIOC->MODER&=~GPIO_MODER_MODER10;//Led amarelo, responsável por indicar se a chave do detonador está ao lado da chave acionada
	GPIOC->MODER|=GPIO_MODER_MODER10_0;

	//Pull-Down para as Chaves

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR0;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR0_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR1;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR1_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR2;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR2_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR3;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR3_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR4;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR4_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR5;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR5_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR6;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR6_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR7;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR7_1;

	GPIOC->PUPDR&=~GPIO_PUPDR_PUPDR13;
	GPIOC->PUPDR|=GPIO_PUPDR_PUPDR13_1;

	GPIOC->MODER&=~GPIO_MODER_MODER13;//botão start, usado para iniciar o jogo, nesse caso, contido na kit
	GPIOC->MODER&=~GPIO_MODER_MODER13_0;

	//Onde serão ligados os segmentos dos displays
	GPIOB->MODER&=~GPIO_MODER_MODER0;
	GPIOB->MODER|=GPIO_MODER_MODER0_0;

	GPIOB->MODER&=~GPIO_MODER_MODER1;
	GPIOB->MODER|=GPIO_MODER_MODER1_0;

	GPIOB->MODER&=~GPIO_MODER_MODER2;
	GPIOB->MODER|=GPIO_MODER_MODER2_0;

	GPIOB->MODER&=~GPIO_MODER_MODER3;
	GPIOB->MODER|=GPIO_MODER_MODER3_0;

	GPIOB->MODER&=~GPIO_MODER_MODER4;
	GPIOB->MODER|=GPIO_MODER_MODER4_0;

	GPIOB->MODER&=~GPIO_MODER_MODER5;
	GPIOB->MODER|=GPIO_MODER_MODER5_0;

	GPIOB->MODER&=~GPIO_MODER_MODER6;
	GPIOB->MODER|=GPIO_MODER_MODER6_0;

	//ativação dos transistores que controlam a ativação dos displays
	GPIOA->MODER&=~GPIO_MODER_MODER0;
	GPIOA->MODER|=GPIO_MODER_MODER0_0;

	GPIOA->MODER&=~GPIO_MODER_MODER1;
	GPIOA->MODER|=GPIO_MODER_MODER1_0;

	//parâmetros para os timers
	TIM9->PSC|=15999;
	TIM9->ARR|=99;
	TIM9->CR1|=TIM_CR1_CEN;

	TIM10->PSC=15999;
	TIM10->ARR=9;

	TIM11->PSC=15999;
	TIM11->ARR=999;

	TIM10->CR1|=TIM_CR1_CEN;




	while(1)
	{
		if(TIM10->SR&TIM_SR_UIF)//Multiplexa os displays
		{
			TIM10->SR&=~TIM_SR_UIF;
			GPIOB->ODR=display[crt];
			GPIOA->ODR=control[crt];
			crt++;

			if(crt>1)
				crt=0;
		};

		//Acelera o contador de tempo, a variável acelera é incrementada quando uma chave é acionada, acelera o TIM11
		if(acelera==0)
			valor=999;
		if(acelera==1)
			valor=499;
		if(acelera==2)
			valor=199;
		if(acelera==3)
			valor=99;
		if(acelera==5)
			valor=49;

		if(TIM9->SR&TIM_SR_UIF)//Gera aleatoriedade
		{
			TIM9->SR&=~TIM_SR_UIF;
			suffle++;
			if(suffle>7)
				suffle=0;
		}

		suffle1++;//Gera aleatoriedade
		if(suffle1>7)
			suffle1=0;

		//Espera o Start, variável aciona quando o botão start é acionado
		if(!(GPIOC->IDR&GPIO_ODR_ODR_13))
			  start=1;

		if(start)//Onde ocorre o jogo, somente ativado durante o jogo
		{

			//parâmetros iniciais
			if(inicio>0)
			{
				//Atribui os valores para a detonação e o desarme
				chave[suffle]=4;
				chave[suffle1]=8;

				//Se esses valores forem atribuídos a mesma chave
				if(chave[0]+chave[1]+chave[2]+chave[3]+chave[4]+chave[5]+chave[6]+chave[7]!=12)
				{
					zerador();//função responsável por zerar os o valor das chaves e o do acelerador
					//garantia de valores diferentes
					chave[suffle]=4;
					suffle++;

					if(suffle>7)
						suffle=0;

					chave[suffle+2]=8;
				}

				GPIOC->ODR&=~buzzer;//zera o buzzer
				GPIOC->ODR&=~desarme;//zera o led do desarme
				GPIOC->ODR&=~detonador;//zera o led do detonador
				tempo[0]=5;//atribui o valor inicial ao vetor tempo
				conversor();//Função responsável por converter os valores do vetor tempo, contendo inteiros, para o vetor display, que recebe os literais, a nível binário
				tempo[1]=9;
				conversor();
				TIM11->CR1|=TIM_CR1_CEN;//ativa o timer de 1Hz
				//Parâmetro para garantir que a chave será lida somente uma vez
				safe[0]=1;
				safe[1]=1;
				safe[2]=1;
				safe[3]=1;
				safe[4]=1;
				safe[5]=1;
				safe[6]=1;
				safe[7]=1;
				inicio--;//Impede a realização dos parâmetros iniciais no mesmo jogo
			};

			if(TIM11->SR&TIM_SR_UIF)//Estouro do timer, a cada 1 segundo, inicialmente
			{
				TIM11->SR&=~TIM_SR_UIF;//Zera a flag do estouro
				TIM11->ARR=valor;//Atribui o valor de ARR, controlado pela variável acelera
				tempo[1]--;//Reduz o valor do Contador
				conversor();//Converte para o display
				GPIOC->ODR^=buzzer;//Altera o estado do buzzer para o inverso do anterior

				if(tempo[1]<0)//Diminui as dezenas
					{
					 	 tempo[0]--;
					 	 tempo[1]=9;
					 	 conversor();
					};
			};

			if(tempo[0]==0 && tempo[1]==0)//Detonação por tempo
			{
				TIM11->CR1&=~TIM_CR1_CEN;//Timer desativado
				GPIOC->ODR|=buzzer;//Buzzer é ativado
				zerador();//Zera as chaves ativadas e a aceleração do tempo
				inicio=1;//Reseta o sinal de controle para os parâmetros iniciais, necessárias para o próximo jogo
				start=0;//Desativa a execução da estrutura do jogo
			};

			ativa();//Verifica se alguma chave foi apertada
			ajuda();//Led de indicação se existe o desarme ou o detonador ao lado da chave ativada

			//Detecta a explosão da bomba por ativação do detonador
			if((chave[0]==5)||(chave[1]==5)||(chave[2]==5)||(chave[3]==5)||(chave[4]==5)||(chave[5]==5)||(chave[6]==5)||(chave[7]==5))
			{
				 TIM11->CR1&=~TIM_CR1_CEN;//Timer desativado
				 GPIOC->ODR|=buzzer;//Buzzer é ativado
				 tempo[0]=0;//zera o tempo
				 conversor();//Converte para os displays
				 tempo[1]=0;
				 conversor();

				 inicio=1;//Reseta parâmetros
				 start=0;
			};

			//Detecta o desarme da bomba
			if((chave[0]==9)||(chave[1]==9)||(chave[2]==9)||(chave[3]==9)||(chave[4]==9)||(chave[5]==9)||(chave[6]==9)||(chave[7]==9))
			{
				TIM11->CR1&=~TIM_CR1_CEN;//Para o contador
				GPIOC->ODR&=~buzzer;//Zera o buzzer
				zerador();//Zera as chaves
				inicio=1;//Zera os parâmetros iniciais
				start=0;
			};


		};
	};
}




void conversor(void)
{
	  if(tempo[0]==0)
		  display[0]=zero;
	  if(tempo[0]==1)
		  display[0]=um;
	  if(tempo[0]==2)
		  display[0]=dois;
	  if(tempo[0]==3)
		  display[0]=tres;
	  if(tempo[0]==4)
		  display[0]=quatro;
	  if(tempo[0]==5)
		  display[0]=cinco;
	  if(tempo[0]==6)
		  display[0]=seis;
	  if(tempo[0]==7)
		  display[0]=sete;
	  if(tempo[0]==8)
		  display[0]=oito;
	  if(tempo[0]==9)
		  display[0]=nove;


	  if(tempo[1]==0)
		  display[1]=zero;
	  if(tempo[1]==1)
		  display[1]=um;
	  if(tempo[1]==2)
		  display[1]=dois;
	  if(tempo[1]==3)
		  display[1]=tres;
	  if(tempo[1]==4)
		  display[1]=quatro;
	  if(tempo[1]==5)
		  display[1]=cinco;
	  if(tempo[1]==6)
		  display[1]=seis;
	  if(tempo[1]==7)
		  display[1]=sete;
	  if(tempo[1]==8)
		  display[1]=oito;
	  if(tempo[1]==9)
		  display[1]=nove;
}
void ativa(void)
{
	if((GPIOC->IDR&GPIO_ODR_ODR_0)&&(safe[0]==1)){
		chave[0]+=1;
		acelera++;
		safe[0]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_1)&&(safe[1]==1)){
		chave[1]+=1;
		acelera++;
		safe[1]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_2)&&(safe[2]==1)){
	    chave[2]+=1;
	    acelera++;
	    safe[2]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_3)&&(safe[3]==1)){
		chave[3]+=1;
		acelera++;
		safe[3]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_4)&&(safe[4]==1)){
		chave[4]+=1;
		acelera++;
		safe[4]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_5)&&(safe[5]==1)){
		chave[5]+=1;
		acelera++;
		safe[5]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_6)&&(safe[6]==1)){
		chave[6]+=1;
		acelera++;
		safe[6]=0;}
	if((GPIOC->IDR&GPIO_ODR_ODR_7)&&(safe[7]==1)){
		chave[7]+=1;
		acelera++;
		safe[7]=0;}
};

void zerador(void)
{
	chave[0]=0;
	chave[1]=0;
	chave[2]=0;
	chave[3]=0;
	chave[4]=0;
	chave[5]=0;
	chave[6]=0;
	chave[7]=0;

	acelera=0;
};

void ajuda(void)
{
	  if(chave[0]==1 && chave[1]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[0]==1 && chave[7]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[1]==1 && chave[0]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[1]==1 && chave[2]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[2]==1 && chave[1]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[2]==1 && chave[3]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[3]==1 && chave[2]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[3]==1 && chave[4]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[4]==1 && chave[3]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[4]==1 && chave[5]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[5]==1 && chave[4]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[5]==1 && chave[6]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[6]==1 && chave[5]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[6]==1 && chave[7]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[7]==1 && chave[6]==4)
		  GPIOC->ODR|=detonador;

	  if(chave[7]==1 && chave[0]==4)
		  GPIOC->ODR|=detonador;


//------------------------------------------------------------------------------------------


	  if(chave[0]==1 && chave[1]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[0]==1 && chave[7]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[1]==1 && chave[0]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[1]==1 && chave[2]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[2]==1 && chave[1]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[2]==1 && chave[3]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[3]==1 && chave[2]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[3]==1 && chave[4]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[4]==1 && chave[3]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[4]==1 && chave[5]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[5]==1 && chave[4]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[5]==1 && chave[6]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[6]==1 && chave[5]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[6]==1 && chave[7]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[7]==1 && chave[6]==8)
		  GPIOC->ODR|=desarme;

	  if(chave[7]==1 && chave[0]==8)
		  GPIOC->ODR|=desarme;
};
