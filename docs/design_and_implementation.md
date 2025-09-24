[Click here](../README.md) to view the README.

## Design and implementation

The design of this application is minimalistic to get started with code examples on PSOC&trade; Edge MCU devices. All PSOC&trade; Edge E84 MCU applications have a dual-CPU three-project structure to develop code for the CM33 and CM55 cores. The CM33 core has two separate projects for the secure processing environment (SPE) and non-secure processing environment (NSPE). A project folder consists of various subfolders, each denoting a specific aspect of the project. The three project folders are as follows:

**Table 1. Application projects**

Project | Description
--------|------------------------
*proj_cm33_s* | Project for CM33 secure processing environment (SPE)
*proj_cm33_ns* | Project for CM33 non-secure processing environment (NSPE)
*proj_cm55* | CM55 project

<br>

In this code example, at device reset, the secure boot process starts from the ROM boot with the secure enclave (SE) as the root of trust (RoT). From the secured enclave, the boot flow is passed on to the system CPU subsystem where the secure CM33 application starts. After all necessary secure configurations, the flow is passed on to the non-secure CM33 application. Resource initialization for this example is performed by this CM33 non-secure project. It configures the system clocks, pins, clock to peripheral connections, and other platform resources. It then enables the CM55 core using the `Cy_SysEnableCM55()` function. After this, the cores execute their respective firmware.

The same semaphore is also used as a method to synchronize the access to a shared resource by the two CPUs. In this case, a UART block is the resource. Both CPUs print a message to the computer terminal through UART every time the user button is pressed. Before printing a message, both CPUs attempt to lock the semaphore. If it succeeds, it prints the message and then unlocks the semaphore afterwards. If the semaphore is already locked, it keeps trying to lock it until it succeeds.

The firmware has an option to disable the semaphore in the code. The semaphore is no longer locked by the CPUs by simply changing `#define ENABLE_SEMA` to *0u* in the *ipc_def.h* file; additionally, the kit LED turns ON. Without the semaphore to synchronize access to the UART block, messages from both CPUs might overlap.

**Figure 1. Firmware flowchart**

![](../images/flowchart.png)