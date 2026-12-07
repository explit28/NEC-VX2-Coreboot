# English without altering signed packages

Open [the offline label finder](index.html) next to a Japanese screen. It translates selected everyday technical labels and explains the effect of a control; it does not load, rewrite or redistribute NEC resources. The two replacement executables are English from source.

The analyzed NPSpeed.exe contains Japanese (LANGID 1041) RT_DIALOG and RT_STRING resources plus bitmaps, icons, RCDATA and a manifest. nbMain, nbRefresh and nbSched have LANGID 1041 dialogs, menus, strings and accelerators. nbMain and NPSpeed have embedded certificate tables. The corresponding MSI databases have ProductLanguage 1041 and Japanese Control/LaunchCondition descriptions. The battery Help CHM includes HTML/JavaScript; ECO has family-selectable help. Keyboard DPInst has multilingual resources including 1033 (English); that does not localize the NEC user-mode application or make it compatible. The separate Fn package has packaged OSD/resource CABs, DLLs and INIs; the battery and ECO packages have scheduled-task XML. Do not translate registry keys, INF device models, scheduler paths, MSI property names or command switches.

No tested, supported drop-in English resource pack was found for the two original apps. A binary edit would change Authenticode-covered bytes; changing even an INF can invalidate its catalog membership. Changing an MSI or transform can affect its signature or trust policy. No modified executables, translated CHMs, MSI transforms, extracted strings, dialog templates or resource patches are distributed. The companion uses new prose and does not change identifiers, formatting tokens or original behavior.

## What can actually be presented in English?

Use the independent English battery and ECO applications on Windows 11. Their output, help and Windows file descriptions are English at runtime. They implement a subset of the vendor applications' functions. No translated NEC application is shipped. The offline HTML is a vocabulary aid only.

There is also an independent English device guide. From the **extracted ZIP**, run the following in PowerShell. The live command reads present PnP hardware IDs, compares them with exact catalog INF model IDs, and shows English names and guidance even on a Japanese desktop. It does not change Device Manager, load OEM code or recommend installing a matching legacy driver.

```powershell
.\localization\Get-EnglishDeviceGuide.ps1
.\localization\Get-EnglishDeviceGuide.ps1 -HardwareId 'ACPI\NCT0011'
.\localization\Get-EnglishDeviceGuide.ps1 -Catalog | Format-List
```

The last command lists all 20 entries in English and Japanese. Exact-ID mode can return no match; installer-only entries, generic compatible IDs and subsystem variants cannot be identified reliably by name. A catalog match is not proof the driver is installed.

| Catalog package(s) | English resource or interface actually identified | Windows 11 decision |
|---|---|---|
| ECO Mode Setting Tool | Japanese NPSpeed dialogs and strings; the English resources in setup.exe do not localize NPSpeed. No supported external English pack established. | Independent ECO Key now provides a native tray UI and optional console observation; only Balanced and Power Saver can be selected. |
| Battery Refresh & Diagnostic Tool | Japanese main, refresh and scheduler dialogs, CHM help, Japanese MSI. External task XML is not a language catalog. | Independent Battery Information displays class measurements in the tray window or console; no refresh, scheduling or charging controls. |
| Hotkey utility | amd64/kbdmgrres.cab includes actual en-US and ja-JP kbdmgr.resources.dll satellite files. This is evidence for the keyboard manager component only. | Use supplied language selection on a licensed original system where supported; no satellite transplant. English device guide covers hardware identification, not Fn OSD. |
| ALPS pointing device | Apoint.exe has both English (1033) and Japanese (1041) UI resources, not just an English installer. The separate US EULA is not a language pack. | Use Windows touchpad settings or current supported ALPS software for gestures. |
| Intel display; Realtek audio | Intel has en-US/setup.exe.mui and Realtek Audio/setup.ini declares 0x0409 default/supported with Audio/0x0409.ini. These are actual external **setup** resources. | Use the English language supplied by the supported driver/application. No evidence all vendor control panels switch with setup. |
| NEC keyboard; Lenovo power management | NECMFK has Japanese embedded UI; DPInst has English. An English service resource does not create a power configuration UI. | Keep keyboard input, power handling and English identification separate. No editing INF, SYS, CAT or service resources. |
| Peak Shift; HDD Active Protection System | English resources in sampled setup launchers; no verified switch for the installed peak-shift or disk-protection application. | Peak Shift depends on the battery stack; HDD protection requires matching hardware. No software emulation. |
| Intel chipset, AHCI/RAID and Management Engine; Chicony mouse | Sampled installers contain 1033; Intel RST includes localized app resources. No runtime language switch verified for the mouse. | Prefer supported storage/input/device handling. The optional mouse is not the touchpad. |
| Intel Ethernet, Wi-Fi and Bluetooth; O2Micro/BayHub card reader; monitor INF/profile; Wake-on-LAN | Drivers, monitor metadata, adapter configuration or installer UI. An English resource in a SYS/DPInst is not an English end-user application. | Use Windows network, display and power settings; the independent guide labels exact INF matches. |

For an already licensed **Windows 10 installation in Japan**, check the vendor application's own language menu or the original installer on an English Windows display language before considering any patch. The catalog proves the resources above exist; interactive selection and fallback were not tested. No documented, authorized mechanism was found for adding English resources to the two Japanese-only applications on Windows 11. External MUI/INI files and local-only edits do not remove the [use and modification restrictions](../licenses/README.md).

**Implemented vendor-language selection:** The exact Intel display ZIP contains a documented `-l<LCID>` switch in INTELHDG/Installation_Readme.txt, section VII, and ships the matching US-English MUI. The following independent helper verifies the exact archive digest and MUI entry and previews `INTELHDG\Setup.exe -l0x0409`. This selects English for the original installer itself without altering signed files or the Windows display language.

```powershell
.\localization\Start-EnglishDisplaySetup.ps1 -Archive C:\Downloads\18q1_t6_grp_11.zip
```

Only on an eligible licensed PC-VKT16XZG2 running Windows 10 in Japan, add `-Launch -LicensedUseInJapan` to open the interactive English setup. No silent install, downgrade or reboot switch is supplied. Cancel the wizard if only inspecting its language. Windows 11 is excluded from launch. Only preview, selection of the documented option and presence of the English MUI were tested here; the rendered wizard has not been observed. No vendor files accompany the helper.
