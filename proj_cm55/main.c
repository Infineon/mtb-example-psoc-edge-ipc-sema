/*****************************************************************************
* File Name        : main.c
*
* Description      : This source file contains the main routine for non-secure 
*                    application in CM55 CPU for the IPC semaphore application
*
* Related Document : See README.md
*
******************************************************************************
* (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*****************************************************************************/
#include "cy_pdl.h"
#include "ipc_def.h"
#include "retarget_io_init.h"
#include <stdlib.h>

/*****************************************************************************
* Macros
*****************************************************************************/
#if ENABLE_SEMA
#define LED_STATE   CYBSP_LED_STATE_OFF
#else
#define LED_STATE   CYBSP_LED_STATE_ON
#endif


/*****************************************************************************
* Global Variables
*****************************************************************************/


/*****************************************************************************
* Function Name: main
******************************************************************************
* Summary:
* This is the main function of the CM55 CPU application.
* It tries to acquire the semaphore and print message to UART.
* 
*
* Parameters:
*  void
*
* Return:
*  int
*
*****************************************************************************/
int main(void)
{
    cy_rslt_t result;
    cy_en_ipcsema_status_t ipc_status;

    /* Initialize the device and board peripherals */
    result = cybsp_init();

    /* Board init failed. Stop program execution */
    if (CY_RSLT_SUCCESS != result)
    {
        handle_app_error();
    }

    Cy_GPIO_Write(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, LED_STATE);

    /* Enable global interrupts */
    __enable_irq();

    ipc_status = Cy_IPC_Sema_Init(IPC_CHANNEL_NUM, 0UL, NULL);

    if(ipc_status != CY_IPC_SEMA_SUCCESS)
    {
        handle_app_error();
    }

    init_retarget_io();

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
    printf("\x1b[2J\x1b[;H");

    printf("******************  PSOC Edge MCU: IPC Semaphore Example  ****************** \r\n\n");

    printf("<Press the kit's user button to print messages>\r\n\n");

    /* Wait for UART traffic to stop */
    while(!(Cy_SCB_UART_IsTxComplete(CYBSP_DEBUG_UART_HW))) {}

#if ENABLE_SEMA
    Cy_IPC_Sema_Clear(SEMA_NUM, false);

    /* Wait for CM33 to acquire the semaphore */
    while(Cy_IPC_Sema_Status(SEMA_NUM) == CY_IPC_SEMA_STATUS_UNLOCKED) {}
#endif

    for (;;)
    {
        if (Cy_GPIO_Read(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_PIN) == 0)
        {
        #if ENABLE_SEMA
            /* Wait for CM33 to set the semaphore */
            while(Cy_IPC_Sema_Status(SEMA_NUM) == CY_IPC_SEMA_STATUS_UNLOCKED) {}
        #endif

            printf("Message sent from CM55 \r\n");

        #if ENABLE_SEMA
            /* Release semaphore */
            Cy_IPC_Sema_Clear(SEMA_NUM, false);
        #endif
        }
    }
}

/* [] END OF FILE */