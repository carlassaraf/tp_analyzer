# Graph Report - tp_analyzer  (2026-11-29)

## Corpus Check
- 139 files · ~144,240 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 93 file(s) not represented in the graph (top: (none) 20, .kicad_mod 12, .asc 10)
- WARNING: 93 of 273 files seen (34%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 767 nodes · 1126 edges · 90 communities (41 shown, 49 thin omitted)
- Extraction: 85% EXTRACTED · 15% INFERRED · 0% AMBIGUOUS · INFERRED: 167 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `1928cf61`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- ui_contTopBar_create
- _ui_screen_change
- ui.h
- UI Helpers
- Analog PCB Revision
- Zephyr Subsystem Headers
- DSP & Math Includes
- Device State & App Run
- ADC Stream Bindings
- Product Block Architecture
- Firmware Threads & Peripherals
- app CMakeLists (tp_analyzer project)
- MCP42xx Bindings
- MCP41xx Bindings
- ui_destroy
- ui_scrDatetime.c
- scr_fft.c
- _ui_anim_user_data_t
- AGC Design Decisions
- scr_boot.c
- Architecture & Market Docs
- Voltage/Current Channels
- West Manifest
- BOM Export Script
- Gain Stage & LTspice
- ui_scrFFT.c
- ui_scrInformation.c
- DSP Algorithms & Competitors
- AGC Diagram
- Antialiasing Filter
- Powman RTC Binding
- Power Architecture
- screen_manager.c
- Producer-Consumer Threads
- Digital Board & Peak Detectors
- Firmware Status & Risks
- ui_object_set_themeable_style_property
- Graphify Rules
- Power & SD Storage
- Block Diagram Fig.1
- measurements.c
- RP2350B Development Board README
- Desacople y lista de componentes
- adc_stream_rpi_pico.c
- ui_thread.c
- kernel
- chart.c
- ui_scrOscilloscope.c
- West workspace (zephyr-workspace)

## God Nodes (most connected - your core abstractions)
1. `ui_object_set_themeable_style_property()` - 19 edges
2. `_ui_screen_change()` - 17 edges
3. `ui_contTopBar_create()` - 12 edges
4. `animation_move_to_side()` - 12 edges
5. `Digital board README (peak ADC and IO expander)` - 12 edges
6. `ui_init()` - 10 edges
7. `ui_destroy()` - 10 edges
8. `Analog front end PCB revision doc` - 10 edges
9. `screen_update_fft_data()` - 9 edges
10. `ui_thread()` - 9 edges

## Surprising Connections (you probably didn't know these)
- `Auto-rango en firmware (umbrales 1,3 V / 0,6 V)` --semantically_similar_to--> `Histeresis AGC y congelamiento de ganancia por bloque`  [INFERRED] [semantically similar]
  hardware/analog/canal_corriente.md → docs/architecture.md
- `Voltage channel (6x47k, ZMPT101B, burden 100 ohm, variable gain)` --semantically_similar_to--> `T1 ZMPT101B voltage transformer`  [INFERRED] [semantically similar]
  simulations/README.md → hardware/analog/revision_pcb.md
- `BAT54S protection diode` --semantically_similar_to--> `BAT54S ADC protection replaces Zener BZV55C3V3`  [INFERRED] [semantically similar]
  hardware/bom_pedido_elemon.md → simulations/README.md
- `Etapa de ganancia MCP41010 como divisor (G=256/D)` --implements--> `Etapa de ganancia LM358 + MCP41010 (G=256/D)`  [INFERRED]
  hardware/analog/calculos_front_end.md → docs/architecture.md
- `ui_destroy()` --calls--> `ui_scrMeasure_screen_destroy()`  [INFERRED]
  zephyr-workspace/app/src/lvgl/ui/ui.c → zephyr-workspace/app/src/lvgl/ui/screens/ui_scrMeasure.c

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Lazo AGC: etapa de ganancia, detectores de pico, MCP3204, MCP23017 y firmware** — docs_architecture_mcp41010_gain_stage, docs_architecture_peak_detectors, docs_architecture_mcp3204, docs_architecture_mcp23017, docs_architecture_hysteresis_block_freeze [EXTRACTED 0.95]
- **AGC feedback loop components** — docs_assets_agc_diagram_lm358_mcp41010, docs_assets_agc_diagram_peak_detector, docs_assets_agc_diagram_mcp3204 [EXTRACTED 1.00]
- **Cadena de senal del canal analogico (burden, filtro RF, ganancia, MFB, proteccion ADC)** — hardware_analog_calculos_front_end_current_channel, hardware_analog_calculos_front_end_gain_stage, hardware_analog_calculos_front_end_mfb_filter, hardware_analog_calculos_front_end_adc_protection [EXTRACTED 1.00]
- **Simulated analog front end signal chain** — simulations_readme_current_channel, simulations_readme_voltage_channel, simulations_readme_peak_detector, simulations_readme_vbias_buffer, simulations_readme_bat54s_protection [EXTRACTED 1.00]
- **Optional driver/service libraries linked into app_lib** — zephyr_workspace_app_drivers_adc_stream_cmakelists_adc_stream, zephyr_workspace_app_drivers_powman_rtc_cmakelists_powman_rtc, zephyr_workspace_app_drivers_mcp4xxx_cmakelists_mcp4xxx, zephyr_workspace_app_services_dsp_cmakelists_dsp [EXTRACTED 1.00]
- **Devboard selectable power path** — hardware_devboard_readme_boost_module, hardware_devboard_readme_jp1_power_select, hardware_devboard_readme_ams1117 [EXTRACTED 1.00]
- **Digital board SPI and chip-select chain** — hardware_digital_readme_mcp23017, hardware_digital_readme_mcp3204, hardware_digital_readme_mcp41010, hardware_digital_readme_spi_series_resistors [EXTRACTED 1.00]
- **Flujo productor-cola-consumidor del firmware** — docs_architecture_adc_stream_driver, docs_architecture_ad_thread, docs_architecture_screen_update_msgq, docs_architecture_ui_thread, docs_architecture_screen_manager [EXTRACTED 1.00]
- **Producers feeding screen_update_msgq** — docs_assets_firmware_producer_consumer_ad_thread, docs_assets_firmware_producer_consumer_rtc_timer, docs_assets_firmware_producer_consumer_screen_update_msgq, docs_assets_firmware_producer_consumer_ui_thread [EXTRACTED 1.00]
- **Power chain from phases to system rail with battery backup** — docs_assets_power_architecture_phases, docs_assets_power_architecture_rectifier, docs_assets_power_architecture_smps, docs_assets_power_architecture_system_rail, docs_assets_power_architecture_battery [EXTRACTED 1.00]

## Communities (90 total, 49 thin omitted)

### Community 0 - "ui_contTopBar_create"
Cohesion: 0.12
Nodes (11): ui_contTopBar_create(), ui_comp_contTopBar_create_hook(), ui_event_scrMeasure_btnBack(), ui_scrMeasure_screen_destroy(), ui_scrMeasure_screen_init(), ui_scrMenu_screen_init(), ui_scrSettings_screen_init(), ui_event_scrTimeout_btnBack() (+3 more)

### Community 1 - "_ui_screen_change"
Cohesion: 0.27
Nodes (9): ui_event_scrMenu_cardAjustes(), ui_event_scrMenu_cardFFT(), ui_event_scrMenu_cardMediciones(), ui_event_scrMenu_cardOscilloscope(), ui_event_scrSettings_btnBack(), ui_event_scrSettings_cntDatetime(), ui_event_scrSettings_cntInfo(), ui_event_scrSettings_cntScreen() (+1 more)

### Community 3 - "UI Helpers"
Cohesion: 0.09
Nodes (37): scr_unloaded_delete_cb(), _ui_anim_callback_free_user_data(), _ui_anim_callback_get_height(), _ui_anim_callback_get_image_angle(), _ui_anim_callback_get_image_frame(), _ui_anim_callback_get_image_zoom(), _ui_anim_callback_get_opacity(), _ui_anim_callback_get_width() (+29 more)

### Community 4 - "Analog PCB Revision"
Cohesion: 0.08
Nodes (42): Analog front end PCB revision doc, Pre-assembly checklist and assembly order, Home fabrication (toner transfer, FeCl3, no plated holes), Mains (HV) zone with reinforced isolation, J10 SCT-013 jack CUI SJ1-3523N, J1 mains input solder pads, J2 analog board 2x7 IDC connector, T1 ZMPT101B voltage transformer (+34 more)

### Community 5 - "Zephyr Subsystem Headers"
Cohesion: 0.08
Nodes (22): device, mcp4xxx_decrement(), mcp4xxx_get(), mcp4xxx_hw_shutdown(), mcp4xxx_increment(), mcp4xxx_read_reg(), mcp4xxx_read_status(), mcp4xxx_read_tcon() (+14 more)

### Community 6 - "DSP & Math Includes"
Cohesion: 0.16
Nodes (11): datetime_click_cb(), datetime_field_for_obj(), datetime_field_update_labels(), datetime_lock_input_group(), datetime_pop_encoder_diff(), datetime_restore_full_input_group(), datetime_save_cb(), scr_datetime_deinit() (+3 more)

### Community 7 - "Device State & App Run"
Cohesion: 0.10
Nodes (14): app_run(), dev_state_get(), dev_state_init(), dev_state_kick_activity(), dev_state_set_off_timeout(), dev_state_set_screen_timeout(), dev_state_set_timeout_cb(), encoder_activity_cb() (+6 more)

### Community 8 - "ADC Stream Bindings"
Cohesion: 0.07
Nodes (27): const, child-binding, description, properties, required, compatible, description, description (+19 more)

### Community 10 - "Product Block Architecture"
Cohesion: 0.09
Nodes (22): Fig. 3 AGC control loop diagram, AGC block (8x MCP41010 + LM358, peak detectors, 2x MCP3204, MCP23017 CS), Universal analog frontend (4x ZMPT101B + 4x SCT-013), Local interface (TFT 3.5in ILI9486 + rotary encoder), Power supply block (3-phase rectifier + SMPS + Li-ion battery power path), RP2350B acquisition and processing (DMA ping-pong, CMSIS-DSP, topology detection, MCSA), Storage (microSD FATFS CSV logs + RTC), Three-phase grid under measurement (L1, L2, L3, N) (+14 more)

### Community 11 - "Firmware Threads & Peripherals"
Cohesion: 0.11
Nodes (18): ad_thread (priority 2), adc_msgq (k_msgq of adc_stream_block), adc_stream driver (free-run ADC + DMA, app-local), dev_state (screen_timeout / off_timeout k_timers), Display ILI9486 (mipi_dbi bitbang 480x320), Encoder (gpio-qdec + gpio-keys to LVGL indev), rtc_timer (k_timer 60 s), screen_update_msgq (depth 10, keeps last msg per command/channel) (+10 more)

### Community 12 - "app CMakeLists (tp_analyzer project)"
Cohesion: 0.25
Nodes (8): app CMakeLists (tp_analyzer project), adc_stream static library, mcp4xxx static library, powman_rtc static library, mcp4xxx_sample application, dsp static library, app_lib static library, ui static library (SquareLine generated)

### Community 13 - "MCP42xx Bindings"
Cohesion: 0.11
Nodes (17): compatible, description, include, description, enum, required, type, properties (+9 more)

### Community 15 - "MCP41xx Bindings"
Cohesion: 0.13
Nodes (14): compatible, description, include, description, enum, required, type, properties (+6 more)

### Community 16 - "ui_destroy"
Cohesion: 0.22
Nodes (6): ui_scrBoot_screen_destroy(), ui_scrBoot_screen_init(), ui_scrMenu_screen_destroy(), ui_scrSettings_screen_destroy(), ui_destroy(), ui_init_minimal()

### Community 17 - "ui_scrDatetime.c"
Cohesion: 0.40
Nodes (3): ui_event_scrDatetime_btnBack(), ui_scrDatetime_screen_destroy(), ui_scrDatetime_screen_init()

### Community 18 - "scr_fft.c"
Cohesion: 0.06
Nodes (44): animation_move_to_side(), ui_input_activity_new(), ui_input_activity_reset(), ui_input_idle_ms(), screen_update_fft_data(), screen_update_plot_data(), change_signal_cb(), change_span_cb() (+36 more)

### Community 19 - "_ui_anim_user_data_t"
Cohesion: 0.12
Nodes (10): del_component_child_event_cb(), get_component_child_event_cb(), ui_comp_get_child(), ui_anim_user_data_t, _ui_anim_user_data_t, imgset, imgset_size, target (+2 more)

### Community 20 - "AGC Design Decisions"
Cohesion: 0.22
Nodes (9): Driver adc_stream (DMA ping-pong), Control automatico de ganancia (AGC), Histeresis AGC y congelamiento de ganancia por bloque, MCP23017 (expansor de CS por I2C), Etapa de ganancia LM358 + MCP41010 (G=256/D), Driver app-local MCP4xxx (decision), RP2350B en SoM Core2350B0, PGA MCP6S21 (diseno original de AGC) (+1 more)

### Community 21 - "scr_boot.c"
Cohesion: 0.18
Nodes (3): screen_manager_go_to(), timer_cb(), on_dev_state_timeout()

### Community 22 - "Architecture & Market Docs"
Cohesion: 0.22
Nodes (9): Arquitectura del Proyecto - Analizador Trifasico (TP Analyzer), Conectores jack 3.5 mm / GX12 (seguridad TC), Sensado de corriente SCT-013-000, Estudio de Mercado y Diseno de Analizador Trifasico, Front end analogico: calculo y justificacion de componentes, Canal de corriente (burden 15 ohm, filtro RF, ganancia), Canal de medicion de corriente: diseno y justificacion, Burden RB = 15 ohm (+1 more)

### Community 23 - "Voltage/Current Channels"
Cohesion: 0.33
Nodes (6): Neutro virtual resistivo (4x 1 MOhm), Sensado de tension ZMPT101B, Referencia VBIAS 1,65 V (divisor + seguidor U1A), Canal de tension (6x47k, burden 100 ohm, ZMPT101B), Seguidor VBIAS U3 con 47 ohm + 1 uF, Todo referido a VBIAS (tierra de senal)

### Community 24 - "West Manifest"
Cohesion: 0.22
Nodes (8): name-allowlist, manifest, projects, version, import, name, revision, url

### Community 26 - "Gain Stage & LTspice"
Cohesion: 0.25
Nodes (8): Etapa de ganancia MCP41010 como divisor (G=256/D), Verificacion por simulacion LTspice, Tabla de desfasajes por armonica y calibracion, Presupuesto de error a 50 Hz y calibracion, Etapa de ganancia U1 + MCP41010 (no inversor, divisor a VBIAS), Limites del LM358 a 5 V (excursion 0,25-3,05 V, G max 32), Cuidados MCP41010 (D>=8, sin shutdown), Pull-downs 1 kOhm contra distorsion de cruce del LM358

### Community 27 - "ui_scrFFT.c"
Cohesion: 0.40
Nodes (3): ui_event_scrFFT_cntBack(), ui_scrFFT_screen_destroy(), ui_scrFFT_screen_init()

### Community 28 - "ui_scrInformation.c"
Cohesion: 0.40
Nodes (3): ui_event_scrInformation_btnBack(), ui_scrInformation_screen_destroy(), ui_scrInformation_screen_init()

### Community 29 - "DSP Algorithms & Competitors"
Cohesion: 0.29
Nodes (6): Algoritmos DSP (FFT, RMS, THD, MCSA), MCSA: analisis de firma de corriente del motor, Deteccion automatica de topologia estrella/triangulo, Fluke 1777, Hioki PQ3198, Megger MPQ1000

### Community 30 - "AGC Diagram"
Cohesion: 0.33
Nodes (5): LM358 + MCP41010 variable gain stage (G=256/D, SPI), 2x MCP3204 peak ADC (SPI), Passive peak detector (from secondary), RP2350B internal ADC (full waveform, 8 channels), TV signal / current clamp (voltage or current)

### Community 31 - "Antialiasing Filter"
Cohesion: 0.29
Nodes (6): Proteccion de ADC con BAT54S (no Zener), Analisis de pliegue desde 8690 Hz (fs 10240 Hz), Filtro antialiasing MFB 2do orden (f0 2,61 kHz, Q 0,755), Puntos abiertos del front end, Propuesta: muestrear a 20480 Hz y diezmar, Filtro MFB U2 de valores fijos

### Community 32 - "Powman RTC Binding"
Cohesion: 0.29
Nodes (6): compatible, description, include, properties, reg, required

### Community 33 - "Power Architecture"
Cohesion: 0.33
Nodes (6): Li-ion 18650 battery with continuous power path management, Phase inputs L1, L2, L3, Three-phase rectifier bridge (tolerates loss of 1 or 2 phases), Safe shutdown sequence (display off, close SD files, log to EVENTOS.CSV), Ultra-wide-input switching supply, System rail (MCU RP2350B + display + AGC frontend)

### Community 34 - "screen_manager.c"
Cohesion: 0.27
Nodes (6): ui_topbar_update_datetime(), destroy_timer_cb(), screen_manager_get_active_screen(), screen_manager_step(), screen_manager_update_datetime(), screen_update_datetime()

### Community 35 - "Producer-Consumer Threads"
Cohesion: 0.40
Nodes (5): ad_thread (prioridad 2), screen_manager (maquina de estados de pantallas), screen_update_msgq (coalescing por comando/canal), ui_thread (prioridad 1, LVGL), Interfaz de usuario (TFT ILI9486 + encoder)

### Community 36 - "Digital Board & Peak Detectors"
Cohesion: 0.50
Nodes (5): Placa digital (hub IDC 2x13 al RP2350B), MCP3204 (ADC SPI de detectores de pico), Detectores de pico pasivos, ADS1115 externo para detectores de pico (diseno original), Detector de pico pasivo de media onda (BAT54, 470 nF, 1 MOhm)

### Community 37 - "Firmware Status & Risks"
Cohesion: 0.67
Nodes (3): Estado de implementacion vs diseno objetivo, Riesgos y decisiones abiertas, Particion de firmware en dos nucleos del RP2350B

### Community 38 - "ui_object_set_themeable_style_property"
Cohesion: 0.23
Nodes (12): ui_get_theme_value(), _ui_local_style_create(), _ui_local_style_property_setting_create(), _ui_local_style_property_setting_delete(), _ui_local_style_property_setting_t, _ui_local_style_t, ui_object_set_local_style_property(), ui_object_set_themeable_style_property() (+4 more)

### Community 43 - "measurements.c"
Cohesion: 0.08
Nodes (15): adc_stream_frame_get_block(), dsp_fft_init(), dsp_fft_run(), dsp_get_frequency_bins(), signal_stats_compute(), signal_stats_frequency(), fft_init(), get_scale() (+7 more)

### Community 44 - "RP2350B Development Board README"
Cohesion: 0.29
Nodes (8): RP2350B Development Board README, AMS1117-3.3 regulator (U2), U5 PCBoard.ca mini boost converter 5V socket, Core2350B0 RP2350B module (U1), ILI9486 3.5in TFT shield with microSD (U4), JP1 VSYS source select jumper, Devboard power architecture (VBAT/USB/5V to VSYS to 3V3), SW1 rotary encoder

### Community 60 - "ui_thread.c"
Cohesion: 0.23
Nodes (8): screen_manager_init(), is_refresh_cmd(), screen_update(), screen_update_cmd_push(), screen_update_init(), on_measurements_update(), rtc_timer_cb(), ui_thread()

### Community 64 - "kernel"
Cohesion: 0.26
Nodes (6): adc_stream_start(), measurements_get(), noise(), sim_input_fill(), ad_thread(), log_measurements()

### Community 66 - "chart.c"
Cohesion: 0.19
Nodes (14): trace_col(), trace_draw_cb(), trace_invalidate(), ui_chart_trim_redraw_area(), ui_trace_attach(), ui_trace_get_width(), ui_trace_set(), ui_trace_set_color() (+6 more)

### Community 67 - "ui_scrOscilloscope.c"
Cohesion: 0.40
Nodes (3): ui_event_scrOscilloscope_cntBack(), ui_scrOscilloscope_screen_destroy(), ui_scrOscilloscope_screen_init()

## Knowledge Gaps
- **74 isolated node(s):** `imgset`, `imgset_size`, `val`, `AMS1117-3.3 regulator (U2)`, `U5 PCBoard.ca mini boost converter 5V socket` (+69 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 294 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **49 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `_ui_screen_change()` connect `_ui_screen_change` to `ui_contTopBar_create`, `ui_scrOscilloscope.c`, `UI Helpers`, `ui_scrDatetime.c`, `ui_scrFFT.c`, `ui_scrInformation.c`?**
  _High betweenness centrality (0.076) - this node is a cross-community bridge._
- **Are the 10 inferred relationships involving `ui_object_set_themeable_style_property()` (e.g. with `ui_contTopBar_create()` and `ui_scrBoot_screen_init()`) actually correct?**
  _`ui_object_set_themeable_style_property()` has 10 INFERRED edges - model-reasoned connections that need verification._
- **What connects `imgset`, `imgset_size`, `val` to the rest of the system?**
  _74 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `ui_contTopBar_create` be split into smaller, more focused modules?**
  _Cohesion score 0.12280701754385964 - nodes in this community are weakly interconnected._
- **Why does `ui_object_set_themeable_style_property()` connect `ui_object_set_themeable_style_property` to `ui_contTopBar_create`, `ui_scrOscilloscope.c`, `ui_destroy`, `ui_scrDatetime.c`, `ui_scrFFT.c`, `ui_scrInformation.c`?**
  _High betweenness centrality (0.023) - this node is a cross-community bridge._
- **Are the 14 inferred relationships involving `_ui_screen_change()` (e.g. with `ui_event_scrDatetime_btnBack()` and `ui_event_scrFFT_cntBack()`) actually correct?**
  _`_ui_screen_change()` has 14 INFERRED edges - model-reasoned connections that need verification._
- **Should `ui.h` be split into smaller, more focused modules?**
  _Cohesion score 0.09523809523809523 - nodes in this community are weakly interconnected._