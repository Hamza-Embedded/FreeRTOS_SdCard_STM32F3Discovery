
/**
 * @file app_tasks.c
 * @brief FreeRTOS SD card demo task implementation with full debug
 * @author Hamza
 * @date Feb 18, 2026
 */

#include "app_tasks.h"
#include "cmsis_os.h"
#include "fatfs.h"
#include "UART.h"
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "user_diskio_spi.h"

/* Private Variables ---------------------------------------------------------*/
static osThreadId_t sdTaskHandle;
static FATFS FatFs;       // FatFs object
static DSTATUS Stat = STA_NOINIT;

/* Private Function Prototypes -----------------------------------------------*/
static void SDTask(void *argument);
static void SD_Demo_Run(void);
static void SD_Shutdown(void);

/**************************************************************
 * Function: App_Init
 * Description: Creates the SD card demo task
 **************************************************************/
void App_Init(void)
{

//    sdMutex = osMutexNew(&mutex_attr);


    const osThreadAttr_t sdTask_attributes = {
        .name = "SDTask",
        .stack_size = 2048,             // Increased stack for FATFS + buffers
        .priority   = (osPriority_t) osPriorityNormal,
    };
    sdTaskHandle = osThreadNew(SDTask, NULL, &sdTask_attributes);



}

/**************************************************************
 * Function: SDTask
 * Description: FreeRTOS task running the SD card demo
 **************************************************************/
static void SDTask(void *argument)
{
    myprintf("SDTask running...\r\n");

    // Initialize SD card SPI
    MX_FATFS_Init();

    DSTATUS status = USER_SPI_initialize(0);
    if (status != 0)
    {
        myprintf("USER_SPI_initialize failed, cannot mount SD card. Status: 0x%02X\r\n", status);
        osThreadExit();  // Stop task if SD fails
    }

    if (f_mount(&FatFs, "", 1) != FR_OK)
    {
        myprintf("Mount failed!\r\n");
        osThreadExit();
    }

    myprintf("SD card initialized successfully! Stat: 0x%02X\r\n", Stat);

    /* Infinite loop for SD demo */
    for (;;)
    {
        SD_Demo_Run();
        osDelay(5000);  // Delay 5 seconds
    }
}

/**************************************************************
 * Function: SD_Demo_Run
 * Description: Mounts SD, reads test.txt, writes write.txt
 **************************************************************/
static void SD_Demo_Run(void)
{
    FIL fil;
    FRESULT fres;


    myprintf("\r\n~ SD card demo by Hamza ~\r\n");

    // Get SD card stats
    DWORD free_clusters, total_sectors, free_sectors;
    FATFS *getFreeFs;
    fres = f_getfree("", &free_clusters, &getFreeFs);
    myprintf("f_getfree returned: %d\r\n", fres);
    if (fres == FR_OK)
    {
        total_sectors = (getFreeFs->n_fatent - 2) * getFreeFs->csize;
        free_sectors  = free_clusters * getFreeFs->csize;

        myprintf("SD card stats: Total %lu KiB, Free %lu KiB\r\n",
                 total_sectors / 2,
                 free_sectors / 2);
    }
    else
    {
        myprintf("Error getting free space: %d\r\n", fres);
    }

    // Open test.txt for reading (create if missing)
    fres = f_open(&fil, "test.txt", FA_READ | FA_OPEN_EXISTING);
    myprintf("f_open test.txt returned: %d\r\n", fres);
    if (fres != FR_OK)
    {
        myprintf("'test.txt' not found. Creating...\r\n");
        fres = f_open(&fil, "test.txt", FA_WRITE | FA_CREATE_ALWAYS);
        myprintf("f_open create test.txt returned: %d\r\n", fres);
        if (fres == FR_OK)
        {
            char defaultText[] = "Hello from Hamza!";
            UINT bw;
            fres = f_write(&fil, defaultText, strlen(defaultText), &bw);
            f_sync(&fil);
            myprintf("f_write returned: %d, bytes written: %u\r\n", fres, bw);
            f_close(&fil);

            // Reopen for reading
            fres = f_open(&fil, "test.txt", FA_READ);
            myprintf("Reopen test.txt for reading returned: %d\r\n", fres);
            if (fres != FR_OK)
            {
                myprintf("Failed to reopen 'test.txt' for reading\r\n");
                return;
            }
        }
        else
        {
            myprintf("Failed to create 'test.txt'\r\n");
            return;
        }
    }

    // Read first 64 bytes
    char readBuf[65] = {0};
    UINT bytesRead;
    fres = f_read(&fil, readBuf, 64, &bytesRead);
    myprintf("f_read returned: %d, bytes read: %u\r\n", fres, bytesRead);
    if (fres == FR_OK && bytesRead > 0)
    {
        readBuf[bytesRead] = 0; // Null terminate
        myprintf("Read from test.txt: %s\r\n", readBuf);
    }
    else
    {
        myprintf("Error reading from test.txt\r\n");
    }
    f_close(&fil);

    // Write to write.txt
    fres = f_open(&fil, "write.txt", FA_WRITE | FA_CREATE_ALWAYS);
    myprintf("f_open write.txt returned: %d\r\n", fres);
    if (fres == FR_OK)
    {
        char writeBuf[] = "A new file is made!";
        UINT bytesWrote;
        fres = f_write(&fil, writeBuf, strlen(writeBuf), &bytesWrote);
        f_sync(&fil);
        myprintf("f_write to write.txt returned: %d, bytes written: %u\r\n", fres, bytesWrote);
        f_close(&fil);
    }
    else
    {
        myprintf("Failed to open write.txt. f_open returned: %d\r\n", fres);
    }
}
void SD_Shutdown(void)
{
    myprintf("Shutting down SD...\r\n");

    disk_ioctl(0, CTRL_SYNC, 0);  // Flush disk layer
    f_mount(NULL, "", 0);         // Unmount filesystem
    HAL_Delay(200);               // Let SD finish internal writes
}

