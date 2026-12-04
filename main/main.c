#include <pic.h>

unsigned int count = 0;
unsigned char current = 0;
unsigned char request = 0;
unsigned char request_flag = 0;
unsigned char saved_way = 0;
unsigned char emergency_mode = 0;
unsigned char active_button = 0;


/* Timer1 + PORTB Interrupt */
void interrupt ISR()
{
    /* Timer1 interrupt */
    if(TMR1IF == 1)
    {
        TMR1IF = 0;

        /* 50 ms Timer1 reload
           20 MHz crystal, 1:8 prescaler */
        TMR1H = 0x85;
        TMR1L = 0xEE;

        count++;
    }


    /* PORTB change interrupt */
    if(RBIF == 1)
    {
        unsigned char temp;

        temp = PORTB;       // Read PORTB
        RBIF = 0;           // Clear interrupt flag

       if(emergency_mode == 0)
{
    if(RB4 == 1 && current != 0)
    {
        saved_way = current;
        request = 0;
        active_button = 4;
        request_flag = 1;
    }

    else if(RB5 == 1 && current != 1)
    {
        saved_way = current;
        request = 1;
        active_button = 5;
        request_flag = 1;
    }

    else if(RB6 == 1 && current != 2)
    {
        saved_way = current;
        request = 2;
        active_button = 6;
        request_flag = 1;
    }

    else if(RB7 == 1 && current != 3)
    {
        saved_way = current;
        request = 3;
        active_button = 7;
        request_flag = 1;
    }
}
    }
}


/* All ways RED */
void all_red()
{
    RC0 = 1;
    RC1 = 0;
    RC2 = 0;

    RC3 = 1;
    RC4 = 0;
    RC5 = 0;

    RC6 = 1;
    RC7 = 0;
    RB0 = 0;
    
    RB1 = 1;
    RB2 = 0;
    RB3 = 0;
}


/* Way 1 GREEN */
void way1_green()
{
    all_red();

    RC0 = 0;
    RC2 = 1;
}


/* Way 1 YELLOW */
void way1_yellow()
{
    all_red();

    RC0 = 0;
    RC1 = 1;
}


/* Way 2 GREEN */
void way2_green()
{
    all_red();

    RC3 = 0;
    RC5 = 1;
}


/* Way 2 YELLOW */
void way2_yellow()
{
    all_red();

    RC3 = 0;
    RC4 = 1;
}


/* Way 3 GREEN */
void way3_green()
{
    all_red();

    RC6 = 0;
    RB0 = 1;
}


/* Way 3 YELLOW */
void way3_yellow()
{
    all_red();

    RC6 = 0;
    RC7 = 1;
}


/* Way 4 GREEN */
void way4_green()
{
    all_red();

    RB1 = 0;
    RB3 = 1;
}


/* Way 4 YELLOW */
void way4_yellow()
{
    all_red();

    RB1 = 0;
    RB2 = 1;
}


void main()
{
    unsigned char temp;

    /*
       RB0-RB3 = LED outputs
       RB4-RB7 = request inputs
    */
    TRISB = 0xF0;

    /* PORTC all LED outputs */
    TRISC = 0x00;

    PORTB = 0x00;
    PORTC = 0x00;


    /* Timer1 configuration */

    TMR1CS = 0;       // Internal clock

    T1CKPS1 = 1;
    T1CKPS0 = 1;      // Prescaler 1:8

    TMR1H = 0x85;
    TMR1L = 0xEE;     // 50 ms

    TMR1IF = 0;
    TMR1IE = 1;       // Enable Timer1 interrupt

    RBIF = 0;
    RBIE = 1;         // Enable PORTB change interrupt

    PEIE = 1;         // Peripheral interrupt enable
    GIE = 1;          // Global interrupt enable


    /* Read PORTB before enabling operation */
    temp = PORTB;

    /* Start with Way 1 GREEN */
    current = 0;
    count = 0;

    way1_green();

    TMR1ON = 1;


    while(1)
    {
        if(request_flag == 1)
{
    request_flag = 0;
    emergency_mode = 1;

    if(current == 0)
        way1_yellow();

    if(current == 1)
        way2_yellow();

    if(current == 2)
        way3_yellow();

    if(current == 3)
        way4_yellow();

    count = 0;

    while(count < 40);

    current = request;

    if(current == 0)
        way1_green();

    if(current == 1)
        way2_green();

    if(current == 2)
        way3_green();

    if(current == 3)
        way4_green();

    /* Stay here until button released */

    while(1)
    {
        if(active_button == 4 && RB4 == 0)
            break;

        if(active_button == 5 && RB5 == 0)
            break;

        if(active_button == 6 && RB6 == 0)
            break;

        if(active_button == 7 && RB7 == 0)
            break;
    }

    emergency_mode = 0;

    /* Return to interrupted road */

    current = saved_way;

    if(current == 0)
        way1_green();

    if(current == 1)
        way2_green();

    if(current == 2)
        way3_green();

    if(current == 3)
        way4_green();

    count = 0;
	}
/* Normal traffic sequence */

if(count >= 100)
{
    count = 0;

    if(current == 0)
    {
        way1_yellow();

        count = 0;
        while(count < 40);

        count = 0;
        current = 1;
        way2_green();
    }

    else if(current == 1)
    {
        way2_yellow();

        count = 0;
        while(count < 40);

        count = 0;
        current = 2;
        way3_green();
    }

    else if(current == 2)
    {
        way3_yellow();

        count = 0;
        while(count < 40);

        count = 0;
        current = 3;
        way4_green();
    }

    else if(current == 3)
    {
        way4_yellow();

        count = 0;
        while(count < 40);

        count = 0;
        current = 0;
        way1_green();
    }
}
    }
}