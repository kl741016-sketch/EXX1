# [Build environment and tools]

  - Operating system
    - `Ubuntu 16.04` or higher version (Recommand up to `ubuntu 20.04` version for PCIe Gen4/5 platform)

  - Compiler
    `ARM compiler V6.12` or higher version
    - Please install Compiler in `/usr/local/ARMCompiler6.1x` in default

  - Make tool
    GNU make
        This tool is open source and included by ARM compiler tools.

  - Configuration parser and script (for binary image generation)
    - Python Python 3.8.10 (Python 2.7.xx is ok too) or higher version ( Python 3.8.10 is recommended, new Python syntax support)

        Visit http://www.python.org website to download Pyhton.

        Add Pyhton path to your environment variable.

# [Document generation (Cuurently Not Use, It's Okay without installation)]

  - Doxygen V1.8.17 or higher, Graphviz V2.28.0 or higher
      Visit http://www.doxygen.org website to download Doxygen      
      Visit http://www.graphviz.org website to download Graphviz
      
  - Microsoft HTML Help Workshop V4.74.8702.0 or higher
      Visit http://www.microsoft.com and search "help workshop" to download htmlhelp
      
  - Raw HTML
      Run Doxygen GUI "Doxywizard" and open bld/document.doxy file.
      Set working, soruce codes, destination directory.
      Generate Doxygen html documents

  - Compiled HTML (CHM)
      Run HTML Help workshop and open "index.hhp" inside doxygen folder.
      Generate "index.chm" file.

# [How to build]
  - $ python build.py

    - choose the corresponding options
 
  Output files 

   - FW image outfile
     - \_out/Bin/\<SOC\>\_\<Customer\>\_\<Target\>IceLoader.dfw \
        **Marvell downloadable loader image for serial flash boot, will automatically load the fw**
     - \_out/Bin/\<SOC\>\_\<Customer\>\_\<Target\>MbistLoader.dfw \
        **Marvell downloadable loader image for serial flash boot, will automatically load the fw**
     - \_out/Bin/\<SOC\>\_\<Customer\>\_\<Target\>IceLoader.tim \
        **Marvell downloadable loader image for serial flash boot, will automatically load the fw**
     - \_out/Bin/\<SOC\>\_\<Customer\>\_\<Target\>\_Main.dfw \
        **Marvell main firmware image.**
     - \_out/Bin/\<SoCBase\>.dfw \
        **Marvell main firmware image (same as \_out/Bin/\<SOC\>\_\<Customer\>\_\<Target\>_Main.dfw).**
   - Real view debugger file for all CPUs
     - \_out/<\_Cluster\_>/<\_Cluster\_>\_<\_CORE\_>.axf \
        **Real view debugger file for corresponding cluster number and core number**
   - Stastic Data after FW compiling done
     -  \_out/<\_Cluster\_>/<\_Cluster\_>\_<\_CORE\_>.lst \
        **Functions/Variables reference data, record the address section**
     -  \_out/<\_Cluster\_>/<\_Cluster\_>\_<\_CORE\_>.htm \
        **Static Call Graph for image \<\_Cluster\_>\_<\_CORE\_>.axf, record the Call Chain**

# [How to burn code]

## [Boot] Boot from NOR
  Examples by model RamDrive
  
  Boot IceLoader from NOR
  * 1. Boot in uart mode. In `LoaderMain.c`, you should comment the `FirmwareImage_BootFromNor()`, and compile again to get `1333_Standard_Ramdrive0_IceLoader.tim`.

```
    int main (void)
    {
        /// 0. Init the firmware configration data.
        FirmwareConfig_OneTimeInit();

        /// 1. Spin lock one time initialization.
        HalCpu_OneTimeInit(SPIN_LOCK_R8_ADDR); // @SDK5.2 Need to Sync Later

        /// 1. CPU one time initialization.
        Cpu_OneTimeInit(GLOBAL_MONITOR_BAR);

        /// 2. Uart and debug log initialization.
        Uart_OneTimeInit(1);
        Debug_OneTimeInit(NULL, 0);

        /// 3. Set up PLL and clock, only for the SOC platform.
        Clock_OneTimeInit();

        /// 4. Setup the timer for delay counter.
        HalTimer_OneTimeInit(GLOBAL_TIMER_FREQ_HZ);

        /// 5. SPI flash initializaion
        ///TODO:
        HalSflash_OnetimeInit();

        /// 6. DDR one time initialization.
        Dram_OneTimeInit((DramParamTable_t*)&DDR_Config[0]);

        /// 7. Setup dynamic memory allocator.
        MemAllocator_OneTimeInit();

        //FirmwareImage_BootFromNor();  --> `Here !!!!`

        /// 8. Display the monitor menu.
        Mon_LoaderMonitor();

        return 0;
    }
```

  * 2. Upload 1333_Standard_Ramdrive0_IceLoader.dfw. (with Baud Rate = 115200)
  * 3. If you use `Marvell EVB`, change the Baud Rate to 921600, otherwise keeping Baud Rate = 115200.
  * 4. In `LoaderMain.c`, you should `de-comment` the `FirmwareImage_BootFromNor()`, and compile again to get `1333_Standard_Ramdrive0_IceLoader.tim`.

```
    int main (void)
    {
        /// 0. Init the firmware configration data.
        FirmwareConfig_OneTimeInit();

        /// 1. Spin lock one time initialization.
        HalCpu_OneTimeInit(SPIN_LOCK_R8_ADDR); // @SDK5.2 Need to Sync Later

        /// 1. CPU one time initialization.
        Cpu_OneTimeInit(GLOBAL_MONITOR_BAR);

        /// 2. Uart and debug log initialization.
        Uart_OneTimeInit(1);
        Debug_OneTimeInit(NULL, 0);

        /// 3. Set up PLL and clock, only for the SOC platform.
        Clock_OneTimeInit();

        /// 4. Setup the timer for delay counter.
        HalTimer_OneTimeInit(GLOBAL_TIMER_FREQ_HZ);

        /// 5. SPI flash initializaion
        ///TODO:
        HalSflash_OnetimeInit();

        /// 6. DDR one time initialization.
        Dram_OneTimeInit((DramParamTable_t*)&DDR_Config[0]);

        /// 7. Setup dynamic memory allocator.
        MemAllocator_OneTimeInit();

        FirmwareImage_BootFromNor();  --> Here !!!!

        /// 8. Display the monitor menu.
        Mon_LoaderMonitor();

        return 0;
    }
```

  * 5. Input 4 and upload 1333_Standard_Ramdrive0_IceLoader.tim.
  * 6. Input 6 (Write tim file at NOR)

 Boot Main Code from NOR (in IceLoader Code)
  * 1. Input 7 and upload 1333_Standard_Ramdrive0_Main.dfw.
  * 2. Input 8 (Write Main Code at NOR)

 Remove Main Code from NOR (in Main Code)
  * 1. Input esmain
  * 2. reboot

 Ps. Enter bios waiting fw init complete before enter OS