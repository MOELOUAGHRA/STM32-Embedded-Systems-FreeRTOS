"""Read-only checks. Run with Python 3.9 or later."""
import unittest
from pathlib import Path
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parent
LABS = sorted(ROOT.glob("[0-9][0-9]-*/*/*.ioc"))


class Labs(unittest.TestCase):
    def test_projects(self):
        self.assertEqual(len(LABS), 14)
        for lab in LABS:
            with self.subTest(lab=lab.stem):
                folder = lab.parent
                self.assertEqual(lab.stem,folder.name)
                self.assertIn("Mcu.CPN=STM32F401CCU6",lab.read_text(encoding="utf8"))
                self.assertEqual(ElementTree.parse(folder/".project").findtext("name"),lab.stem)
                ElementTree.parse(folder/".cproject")
                self.assertTrue((folder/"Core/Src/main.c").is_file())

    def test_timers(self):
        for pattern, timer, expected in [("03-", "TIM10", 2),("PWM_1Hz","TIM3",1),("PWM_10kHz","TIM3",10000)]:
            lab, = [p for p in LABS if pattern in str(p.relative_to(ROOT))]
            cfg = dict(line.split("=",1) for line in lab.read_text(encoding="utf8").splitlines() if "=" in line)
            counts = (1+int(cfg[timer+".Prescaler"]))*(1+int(cfg[timer+".Period"]))
            self.assertEqual(84_000_000 / counts,expected)

    def test_dma(self):
        lab, = [p for p in LABS if "06-DMA" in p.parts]
        self.assertIn("DMA_CIRCULAR",lab.read_text(encoding="utf8"))
        main = (lab.parent/"Core/Src/main.c").read_text(encoding="utf8")
        self.assertIn("volatile uint32_t adcValue",main)
        self.assertIn("&adcValue, 1)",main)

    def test_rtos(self):
        for lab in LABS:
            if not lab.stem.startswith("TP3"):
                continue
            header = (lab.parent/"Core/Inc/FreeRTOSConfig.h").read_text(encoding="utf8")
            preempt = int("SansPreemption" not in lab.stem)
            self.assertRegex(header,rf"#define\s+configUSE_PREEMPTION\s+{preempt}\b")
            if "Semaphore" in lab.stem:
                main = (lab.parent/"Core/Src/main.c").read_text(encoding="utf8")
                self.assertIn("osSemaphoreNew(1U, 0U",main)


if __name__ == "__main__":
    unittest.main(verbosity=2)
