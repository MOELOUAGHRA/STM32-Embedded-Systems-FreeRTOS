"""Populate only the SDK portions of the CubeIDE labs. Existing edits are preserved."""
import argparse
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parent
HAL = Path("Drivers/STM32F4xx_HAL_Driver")
CMSIS = Path("Drivers/CMSIS")
RT = Path("Middlewares/Third_Party/FreeRTOS/Source")


def sdk_files(sdk, project):
    for part in (CMSIS/"Include", CMSIS/"Device/ST/STM32F4xx/Include", HAL/"Inc"):
        if not (sdk/part).is_dir():
            raise FileNotFoundError(sdk/part)
        for src in (sdk/part).rglob("*.h"):
            yield src.relative_to(sdk)
    yield CMSIS/"Include/core_cm4.h"
    yield CMSIS/"Device/ST/STM32F4xx/Include/stm32f401xc.h"
    yield HAL/"Inc/stm32f4xx_hal.h"
    modules = "hal hal_cortex hal_dma hal_dma_ex hal_exti hal_flash hal_flash_ex hal_flash_ramfunc hal_gpio hal_pwr hal_pwr_ex hal_rcc hal_rcc_ex".split()
    config = (project/"Core/Inc/stm32f4xx_hal_conf.h").read_text(encoding="utf8")
    for key, names in (("ADC","hal_adc hal_adc_ex ll_adc"),("TIM","hal_tim hal_tim_ex"),("UART","hal_uart")):
        if any(line.strip().startswith("#define HAL_"+key+"_MODULE_ENABLED") for line in config.splitlines()):
            modules.extend(names.split())
    for module in modules:
        yield HAL/"Src"/("stm32f4xx_"+module+".c")
    if (project/"Core/Inc/FreeRTOSConfig.h").exists():
        for folder in ("include","portable/GCC/ARM_CM4F","CMSIS_RTOS_V2"):
            for header in (sdk/RT/folder).glob("*.h"):
                yield header.relative_to(sdk)
        for item in ("tasks.c","list.c","queue.c","timers.c","stream_buffer.c","event_groups.c",
                     "portable/GCC/ARM_CM4F/port.c","portable/MemMang/heap_4.c",
                     "CMSIS_RTOS_V2/cmsis_os2.c","CMSIS_RTOS_V2/cmsis_os2.h",
                     "include/FreeRTOS.h","portable/GCC/ARM_CM4F/portmacro.h"):
            yield RT/item
        if (sdk/RT/"croutine.c").is_file():
            yield RT/"croutine.c"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sdk", type=Path)
    parser.add_argument("group", nargs="?", choices=sorted(p.name for p in ROOT.glob("[0-9][0-9]-*")))
    args = parser.parse_args()
    projects = sorted(p.parent for p in ROOT.glob("[0-9][0-9]-*/*/.project")
                      if not args.group or p.parent.parent.name == args.group)
    if not projects:
        parser.error("No lab projects found")
    copies = []
    for project in projects:
        for item in sorted(set(sdk_files(args.sdk,project))):
            src, dest = args.sdk/item, project/item
            if not src.is_file():
                parser.error(f"Missing SDK file: {src}")
            if dest.exists():
                if src.read_bytes() != dest.read_bytes():
                    parser.error(f"Preserving different local file: {dest}")
            else:
                copies.append((src,dest))
    for src,dest in copies:
        dest.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(src,dest)
    print(f"{len(projects)} projects checked, {len(copies)} files added")


if __name__ == "__main__":
    main()
