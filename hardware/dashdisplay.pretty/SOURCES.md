# Footprint sources

The following footprints are from the KiCad 10.0 footprint library and retain its license in LICENSE.KiCad.md.

- [C_0402_1005Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Capacitor_SMD.pretty/C_0402_1005Metric.kicad_mod)
- [C_0603_1608Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Capacitor_SMD.pretty/C_0603_1608Metric.kicad_mod)
- [C_0805_2012Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Capacitor_SMD.pretty/C_0805_2012Metric.kicad_mod)
- [C_1812_4532Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Capacitor_SMD.pretty/C_1812_4532Metric.kicad_mod)
- [Crystal_SMD_3225-4Pin_3.2x2.5mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Crystal.pretty/Crystal_SMD_3225-4Pin_3.2x2.5mm.kicad_mod)
- [DFN-8-1EP_2x2mm_P0.5mm_EP1.05x1.75mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_DFN_QFN.pretty/DFN-8-1EP_2x2mm_P0.5mm_EP1.05x1.75mm.kicad_mod)
- [LED_0603_1608Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/LED_SMD.pretty/LED_0603_1608Metric.kicad_mod)
- [MountingHole_3.2mm_M3_Pad.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/MountingHole.pretty/MountingHole_3.2mm_M3_Pad.kicad_mod)
- [PQFP-160_28x28mm_P0.65mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_QFP.pretty/PQFP-160_28x28mm_P0.65mm.kicad_mod)
- [R_0402_1005Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Resistor_SMD.pretty/R_0402_1005Metric.kicad_mod)
- [R_0603_1608Metric.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Resistor_SMD.pretty/R_0603_1608Metric.kicad_mod)
- [R_0805_2012Metric_Pad1.20x1.40mm_HandSolder.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Resistor_SMD.pretty/R_0805_2012Metric_Pad1.20x1.40mm_HandSolder.kicad_mod)
- [SOIC-14_3.9x8.7mm_P1.27mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_SO.pretty/SOIC-14_3.9x8.7mm_P1.27mm.kicad_mod)
- [SOIC-20W_7.5x12.8mm_P1.27mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_SO.pretty/SOIC-20W_7.5x12.8mm_P1.27mm.kicad_mod)
- [SOT-23-5.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_TO_SOT_SMD.pretty/SOT-23-5.kicad_mod)
- [TestPoint_Pad_1.5x1.5mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/TestPoint.pretty/TestPoint_Pad_1.5x1.5mm.kicad_mod)
- [TestPoint_Pad_2.0x2.0mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/TestPoint.pretty/TestPoint_Pad_2.0x2.0mm.kicad_mod)
- [USB_C_Receptacle_GCT_USB4105-xx-A_16P_TopMnt_Horizontal.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Connector_USB.pretty/USB_C_Receptacle_GCT_USB4105-xx-A_16P_TopMnt_Horizontal.kicad_mod)
- [USON-10_2.5x1.0mm_P0.5mm.kicad_mod](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_SON.pretty/USON-10_2.5x1.0mm_P0.5mm.kicad_mod)

The WR-MM and VISM footprints come from [Würth Elektronik eiSos](https://github.com/WurthElektronik/KiCad-Library). The existing 16-pin file was carried over. The 26-pin file adds attribution and the VISM file corrects the assembly attribute for its through-hole pads. See LICENSE.Wurth.pdf.

The unlatched, polarized WR-MM SMT footprints 690367281676, 690367281876, and 690367282676 are from the same Würth library. Their geometry is preserved and their part fields include the datasheet and manufacturer details.

The [WR-FPC 68612014422 footprint](https://github.com/WurthElektronik/KiCad-Library/blob/master/footprints/Connector_SMD_Wurth.pretty/J_Wurth_WR-FPC_68612014422.kicad_mod) and embedded schematic symbol come from Würth Elektronik eiSos under LICENSE.Wurth.pdf. The footprint preserves the pad geometry, corrects the pitch description, and removes the manufacturer-specific 3D model path.

The RPA0010A land pattern follows drawing 4224047/A in the [TPS56637 datasheet](https://www.ti.com/lit/ds/symlink/tps56637.pdf#page=29). The ISO1042 footprint uses the team's existing Ultra Librarian DWV0008A-IPC_A source.

The shared Souriau footprints were exported from the current Sidewall layout and normalized for front-side library placement.

### Sidewall STEP models

The WR-MM 18- and 26-pin STEP files are from [Würth Elektronik eiSos](https://github.com/WurthElektronik/KiCad-Library/tree/master/3dmodels/Connector_SMD_Wurth.3dshapes). The 8STA shell STEP files are the manufacturer downloads listed for Eaton's [8STA21235PN](https://www.eaton.com/us/en-us/skuPage.8STA21235PN.html) and [8STA21435PN](https://www.eaton.com/us/en-us/skuPage.8STA21435PN.html). Eaton's files contain the shell, flange, and bayonet lugs. The supplier files omit the contact insert and PCB tails. The KiCad footprints rotate the Eaton shells so their rear faces seat at the PCB surface.

### Datalogger footprints

The ADM3057E footprint uses KiCad's [SOIC-20W_7.5x12.8mm_P1.27mm](https://gitlab.com/kicad/libraries/kicad-footprints/-/blob/10.0.0/Package_SO.pretty/SOIC-20W_7.5x12.8mm_P1.27mm.kicad_mod) under LICENSE.KiCad.md. Its silkscreen ends were shortened for the board edge. The pads and courtyard follow the original package.

The CM5 footprint uses two Amphenol 10164227-1001A1RLF receptacles for a 1.5 mm stack. It references the local 10164227-1001a1rlf.stp and CM5R5-3dsteps.step models. Check mounting height and the zero-clearance underside against the [Amphenol drawing](https://docs.rs-online.com/6965/A700000009552059.pdf) and [CM5 datasheet](https://datasheets.raspberrypi.com/cm5/cm5-datasheet.pdf).
