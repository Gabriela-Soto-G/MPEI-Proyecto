// Configuration bits
// PIC18F45K22 Configuration Bit Settings

// 'C' source line config statements
// CONFIG1H
#pragma config FOSC = INTIO67   // Oscillator Selection bits (Internal oscillator block)
#pragma config PLLCFG = OFF     // 4X PLL Enable (Oscillator used directly)
#pragma config PRICLKEN = ON    // Primary clock enable bit (Primary clock is always enabled)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)
// CONFIG2L
#pragma config PWRTEN = OFF     // Power-up Timer Enable bit (Power up timer disabled)
#pragma config BOREN = SBORDIS  // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware only (SBOREN is disabled))
#pragma config BORV = 190       // Brown Out Reset Voltage bits (VBOR set to 1.90 V nominal)
// CONFIG2H
#pragma config WDTEN = OFF      // Watchdog Timer Enable bits (Watch dog timer is always disabled. SWDTEN has no effect.)
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)
// CONFIG3H
#pragma config CCP2MX = PORTB3  // CCP2 MUX bit (CCP2 input/output is multiplexed with RB3)
#pragma config PBADEN = ON      // PORTB A/D Enable bit (PORTB<5:0> pins are configured as analog input channels on Reset)
#pragma config CCP3MX = PORTE0  // P3A/CCP3 Mux bit (P3A/CCP3 input/output is mulitplexed with RE0)
#pragma config HFOFST = ON      // HFINTOSC Fast Start-up (HFINTOSC output and ready status are not delayed by the oscillator stable status)
#pragma config T3CMX = PORTB5   // Timer3 Clock input mux bit (T3CKI is on RB5)
#pragma config P2BMX = PORTD2   // ECCP2 B output mux bit (P2B is on RD2)
#pragma config MCLRE = EXTMCLR  // MCLR Pin Enable bit (MCLR pin enabled, RE3 input pin disabled)
// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = ON         // Single-Supply ICSP Enable bit (Single-Supply ICSP enabled if MCLRE is also 1)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))
// CONFIG5L
#pragma config CP0 = OFF        // Code Protection Block 0 (Block 0 (000800-001FFFh) not code-protected)
#pragma config CP1 = OFF        // Code Protection Block 1 (Block 1 (002000-003FFFh) not code-protected)
#pragma config CP2 = OFF        // Code Protection Block 2 (Block 2 (004000-005FFFh) not code-protected)
#pragma config CP3 = OFF        // Code Protection Block 3 (Block 3 (006000-007FFFh) not code-protected)
// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM not code-protected)
// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection Block 0 (Block 0 (000800-001FFFh) not write-protected)
#pragma config WRT1 = OFF       // Write Protection Block 1 (Block 1 (002000-003FFFh) not write-protected)
#pragma config WRT2 = OFF       // Write Protection Block 2 (Block 2 (004000-005FFFh) not write-protected)
#pragma config WRT3 = OFF       // Write Protection Block 3 (Block 3 (006000-007FFFh) not write-protected)
// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot Block (000000-0007FFh) not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write-protected)
// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection Block 0 (Block 0 (000800-001FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection Block 1 (Block 1 (002000-003FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection Block 2 (Block 2 (004000-005FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection Block 3 (Block 3 (006000-007FFFh) not protected from table reads executed in other blocks)
// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot Block (000000-0007FFh) not protected from table reads executed in other blocks)
// #pragma config statements should precede project file includes.

// Use project enums instead of #define for ON and OFF.
#include <xc.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <pic18F45K22.h>

//Prototypes
void SYSTEM_Initialize(void);
void OSCILLATOR_Initialize(void);
void config_IO(void);
void ADC_Config(void);
void EUSART_Initialize(void);
uint16_t ADC_Read(uint8_t channel);
void UART_Write(char data);
void UART_Write_Text(const char *text);

char Readrx(void);
void INTERRUPT_config(void);
void __interrupt() ISR (void);

void PWM1_config(void);
void PWM1_setdutyvalue(float dutyvalue);
void PWM1_setdutypercentage(char lectura);
void Timer0_config (void);

// LCD 16x2 4 bits
void lcd_init(void);
void lcd_cmd(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_gotoxy(uint8_t col, uint8_t row);
void lcd_puts(const char *s);


// Constant and variable definitions
#define _XTAL_FREQ  16000000
#define _PWM_FREQ  2000
#define VREF_MV 5000

#define LCD_RS LATBbits.LATB2
#define LCD_E  LATBbits.LATB3
#define LCD_D4 LATDbits.LATD4
#define LCD_D5 LATDbits.LATD5
#define LCD_D6 LATDbits.LATD6
#define LCD_D7 LATDbits.LATD7


#define Time_1 0xE5 //Prevalue MSB
#define Time_2 0x00 //Prevalue MLB

char buffer[16];

// ====== TECLADO 4x4 ======
char keypad_scan_once(void);
char keypad_get_key(void);

const char keypad_map[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};


/* ========================================
                    MAIN
   ========================================
*/
void main(void) {
    uint16_t adcval;
    uint16_t adcvalUART[120];
    
    float sum_sq;
    uint16_t adc_rms;
    uint16_t i;
    char tecla;
    
    SYSTEM_Initialize();
    lcd_init();                 // <<< inicializar LCD

    lcd_puts("LCD OK");
    lcd_gotoxy(0,1);
    lcd_puts("Esperando tecla");
    __delay_ms(1000);
    lcd_cmd(0x01);              // borrar pantalla

    while(1)
    {
        tecla = keypad_get_key();
        
        // Mostrar en LCD
        lcd_cmd(0x01);          // clear
        lcd_gotoxy(0,0);
        lcd_puts("Tecla: ");
        lcd_gotoxy(7,0);
        lcd_data(tecla);

        // Enviar por UART como ya hacías
        sprintf(buffer,"%c", tecla);
        UART_Write_Text(buffer);
        __delay_ms(100);
    }
}

//////    Sub-functions    //////

// Setup the MCU.
void SYSTEM_Initialize(void) {
    OSCILLATOR_Initialize();
    config_IO();
    ADC_Config();
    EUSART_Initialize();
    INTERRUPT_config();
    PWM1_config();
    Timer0_config();
}

// Oscillator configuration
void OSCILLATOR_Initialize(void) {
    // 16 MHz HFINTOSC
    OSCCONbits.IRCF = 0b111;   // 16 MHz
    OSCCONbits.SCS  = 0b10;    // Internal Oscillator
}



/* ========================================
            Configuration Ports
   ========================================
 TRIS -> 0 OutPut - 1 Input
 ANEL -> 0 Digital - 1 Analog
*/

void config_IO(void) {
    
    TRISBbits.TRISB0 = 1;
    ANSELBbits.ANSB0 = 0;
    
    TRISBbits.TRISB1 = 0;
    ANSELBbits.ANSB1 = 0;
    
    TRISCbits.TRISC2 = 0;
    ANSELCbits.ANSC2 = 0;
    
    TRISCbits.TRISC6 = 0;
    ANSELCbits.ANSC6 = 0;

    TRISCbits.TRISC7 = 1;
    ANSELCbits.ANSC7 = 0;

    // Config 4x4
    // SALIDAS Pull-up
    
    TRISAbits.TRISA0 = 0;
    ANSELAbits.ANSA0 = 0;
    
    TRISAbits.TRISA1 = 0;
    ANSELAbits.ANSA1 = 0;
    
    TRISAbits.TRISA2 = 0;
    ANSELAbits.ANSA2 = 0;
    
    TRISAbits.TRISA3 = 0;
    ANSELAbits.ANSA3 = 0;
    
    // ENTRADAS    
    TRISAbits.TRISA5 = 1;
    ANSELAbits.ANSA5 = 0;
    
    TRISEbits.TRISE0 = 1;
    ANSELEbits.ANSE0 = 0;
    
    TRISEbits.TRISE1 = 1;
    ANSELEbits.ANSE1 = 0;
    
    TRISEbits.TRISE2 = 1;
    ANSELEbits.ANSE2 = 0;
    
    LATAbits.LATA0 = 1;
    LATAbits.LATA1 = 1;
    LATAbits.LATA2 = 1;
    LATAbits.LATA3 = 1;
    
        // ===== LCD 16x2 (modo 4 bits) =====
    // RS y E en PORTB
    TRISBbits.TRISB2 = 0;   // RS
    TRISBbits.TRISB3 = 0;   // E
    ANSELBbits.ANSB2 = 0;   // Digital
    ANSELBbits.ANSB3 = 0;   // Digital

    // D4..D7 en PORTD
    TRISDbits.TRISD4 = 0;
    TRISDbits.TRISD5 = 0;
    TRISDbits.TRISD6 = 0;
    TRISDbits.TRISD7 = 0;

    // Pines iniciales en 0
    LATBbits.LATB2 = 0;
    LATBbits.LATB3 = 0;
    LATDbits.LATD4 = 0;
    LATDbits.LATD5 = 0;
    LATDbits.LATD6 = 0;
    LATDbits.LATD7 = 0;

    
    
}

/* ========================================
                 Timer Config
   ========================================
*/
void Timer0_config(){    
    TMR0H = Time_1; //Prevalue MSB
    TMR0L = Time_2; //Prevalue LSB    
    INTCONbits.TMR0IE = 1;
    T0CONbits.TMR0ON = 0;
    T0CONbits.T08BIT = 0;
    T0CONbits.T0CS = 0;
    T0CONbits.PSA = 0;
    T0CONbits.T0PS = 0b001;
}

/* ========================================
                PWM CONFIG
   ========================================
*/
void PWM1_config(void){
    unsigned int DC = 500 ;    
    PR2 = 124; // debe ser menor a 255    
    T2CONbits.T2CKPS = 0b10; // preescala    
    CCPTMRS0bits.C1TSEL = 0b00; // TIMER    
    CCP1CONbits.CCP1M = 0b1100; // configuracion pwm
    T2CONbits.TMR2ON=1; //enciendo el timer    
}

/* ========================================
            ADC CONFIGURATION
   ========================================
*/
void ADC_Config(void) {
    // Vref = VDD, aligned to right
    ADCON1bits.PVCFG = 0b00;    // Positive reference connected to AVDD
    ADCON1bits.NVCFG = 0b00;    // Negative reference connected to AVSS
    ADCON2bits.ADCS  = 0b101;   // Fosc/64 for 16MHz
    ADCON2bits.ACQT  = 0b101;   // TAD asquisition time
    ADCON2bits.ADFM  = 1;       // Right justified
    ADCON0bits.ADON  = 1;       // Enable ADC
}

/* ========================================
                INTERRUPT CONFIG
   ========================================
*/
void INTERRUPT_config(void){
    
    INTCONbits.GIE =1;
    INTCONbits.PEIE=1;    
    INTCON2bits.INTEDG0 = 1;
    INTCONbits.INT0IF = 0;
    INTCONbits.INT0IE=1;    
    PIR1bits.RCIF = 0;
    PIE1bits.RCIE= 1;
    INTCONbits.TMR0IF = 0;
}

/* ========================================
                INTERRUPT
   ========================================
*/
void __interrupt() ISR(void){
    
    if(INTCONbits.INT0IF){        
        INTCONbits.INT0IF= 0;
        INTCON2bits.INTEDG0= !INTCON2bits.INTEDG0;
        TMR0H = Time_1;
        TMR0L = Time_2;
        INTCONbits.TMR0IF = 0;
        T0CONbits.TMR0ON = 1; 
        LATBbits.LATB1 = 0;        
    }
    if(INTCONbits.TMR0IF){
        INTCONbits.TMR0IF= 0;
        T0CONbits.TMR0ON = 0;
        LATBbits.LATB1 = 1 ;        
    }    
}
/* ========================================
                PIC INTERNAL PWM
   ========================================
*/
void PWM1_setdutyvalue(float dutyvalue){
    float max = ((1.0/ _PWM_FREQ) / ((1.0/_XTAL_FREQ) * (16.0))) -1.0;
    
    if ((float)dutyvalue > max){
        dutyvalue = (int)max;
    }
    CCPR1L = ((unsigned int)dutyvalue) >> 2;
    CCP1CONbits.DC1B = ((char)dutyvalue) & 0b11;
}

void PWM1_setdutypercentage(char lectura){
    
    float dutyvalue = ((float)lectura/100.0) * 4.0 * (float)(PR2+1) ;  
    
    CCPR1L = ((unsigned int)dutyvalue) >> 2;
    CCP1CONbits.DC1B = ((char)dutyvalue) & 0b11;
    UART_Write(CCPR1L);
}
/* ========================================
                ADC READ
   ========================================
*/
uint16_t ADC_Read(uint8_t channel) {
    ADCON0bits.CHS = channel;   // Chanel selection
    // delay is not required if the ACQT is defined.
    // __delay_us(5);              // Short acquire time
    ADCON0bits.GO_nDONE = 1;    // Start the conversion
    while(ADCON0bits.GO_nDONE); // Wait until conversion finishes
    return ((uint16_t)((ADRESH << 8) + ADRESL));
}


/* ========================================
                 UART
   ========================================
*/
void EUSART_Initialize(void) {
    // Baudrate 115200 @16MHz -> SPBRG = ((Fosc/(64*Baud))-1) with BRGH=0
    // With BRGH=1 more accurate:
    // SPBRG = (Fosc/(16*Baud))-1 = (16e6/(16*115200))-1 ? 7
    TXSTAbits.BRGH = 1;
    BAUDCONbits.BRG16 = 0;
    SPBRG = 8;    // Near to 115200(error ~0.16%)

    TXSTAbits.SYNC = 0;   // Asynchronous
    RCSTAbits.SPEN = 1;   // Enable serial port
    TXSTAbits.TXEN = 1;   // Enable transmitter
    RCSTAbits.CREN = 1;   // Enable receiver
}

// Write char data to the buffer
void UART_Write(char data) {
    while(!PIR1bits.TXIF);  // Wait until buffer is free
    TXREG = data;
}

// Write message data.
void UART_Write_Text(const char *text) {
    while(*text)
    {
        UART_Write(*text++);
    }
}

//Read UART
char Readrx(void){
    char lectura = RCREG;
    PIR1bits.RCIF= 0;
     __delay_ms(500);
    return lectura;

}

/* ========================================
                TECLADO 4x4
   ========================================
Devuelve 0 si no hay tecla o el carácter de la tecla si hay.
*/
char keypad_scan_once(void) {
    unsigned char row;
    for (row = 0; row < 4; row++) {
        // Activo solo la fila que toco a 0
        if (row == 0){
            LATAbits.LATA0 = 0;
            LATAbits.LATA1 = 1;
            LATAbits.LATA2 = 1;
            LATAbits.LATA3 = 1;
        }
        if (row == 1){            
            LATAbits.LATA0 = 1;
            LATAbits.LATA1 = 0;
            LATAbits.LATA2 = 1;
            LATAbits.LATA3 = 1;
        }
        if (row == 2){
            
            LATAbits.LATA0 = 1;
            LATAbits.LATA1 = 1;
            LATAbits.LATA2 = 0;
            LATAbits.LATA3 = 1;
        }
        if (row == 3){
            LATAbits.LATA0 = 1;
            LATAbits.LATA1 = 1;
            LATAbits.LATA2 = 1;
            LATAbits.LATA3 = 0;
        }

        __delay_us(10);
        // Leo columnas
        if (PORTAbits.RA5 == 0){
            return keypad_map[row][0];   
        }
        if (PORTEbits.RE0 == 0){        
            return keypad_map[row][1];            
        }        
        if (PORTEbits.RE1 == 0){
            return keypad_map[row][2];
        }
        if (PORTEbits.RE2 == 0){            
            return keypad_map[row][3];        
        }
    }
    // Si no toco ninguna tecla
    return 0;
}
// Espera a que se pulse y se suelte una tecla
char keypad_get_key(void) {
    char tecla = 0;
    // Esperar a que se pulse
    while (tecla == 0) {
        tecla = keypad_scan_once();
    }
    __delay_ms(20);
    // Esperar a que se suelte
    while (keypad_scan_once() != 0);
    return tecla;
}

// =====================
//     LCD 16x2 4 bits
// =====================

static void lcd_pulse_enable(void)
{
    LCD_E = 1;
    __delay_us(1);   // pulso mínimo
    LCD_E = 0;
    __delay_us(50);  // >37us tiempo de ejecución normal
}

static void lcd_send_nibble(uint8_t nibble)
{
    LCD_D4 = (nibble & 0x01) ? 1 : 0;
    LCD_D5 = (nibble & 0x02) ? 1 : 0;
    LCD_D6 = (nibble & 0x04) ? 1 : 0;
    LCD_D7 = (nibble & 0x08) ? 1 : 0;
    lcd_pulse_enable();
}

static void lcd_write_byte(uint8_t rs, uint8_t data)
{
    LCD_RS = rs;     // 0 = comando, 1 = datos

    // primero nibble alto
    lcd_send_nibble(data >> 4);
    // luego nibble bajo
    lcd_send_nibble(data & 0x0F);
}

void lcd_cmd(uint8_t cmd)
{
    lcd_write_byte(0, cmd);
    if (cmd == 0x01 || cmd == 0x02) {
        // clear display y return home tardan más
        __delay_ms(2);
    }
}

void lcd_data(uint8_t data)
{
    lcd_write_byte(1, data);
}

void lcd_init(void)
{
    // Asumimos pines ya configurados como salidas en config_IO()

    LCD_RS = 0;
    LCD_E  = 0;
    __delay_ms(20);   // tiempo después de power-up

    // Secuencia de arranque en 4 bits (enviando sólo nibbles altos)
    lcd_send_nibble(0x03);
    __delay_ms(5);
    lcd_send_nibble(0x03);
    __delay_us(150);
    lcd_send_nibble(0x03);
    lcd_send_nibble(0x02);  // ahora estamos en modo 4 bits

    // Function set: 4 bits, 2 líneas, 5x8
    lcd_cmd(0x28);
    // Display ON, cursor OFF, blink OFF
    lcd_cmd(0x0C);
    // Entry mode: incrementa, sin desplazamiento
    lcd_cmd(0x06);
    // Clear display
    lcd_cmd(0x01);
    __delay_ms(2);
}

void lcd_gotoxy(uint8_t col, uint8_t row)
{
    uint8_t addr;

    if (row == 0)
        addr = 0x00 + col;
    else
        addr = 0x40 + col;   // segunda línea

    lcd_cmd(0x80 | addr);
}

void lcd_puts(const char *s)
{
    while (*s) {
        lcd_data(*s++);
    }
}
