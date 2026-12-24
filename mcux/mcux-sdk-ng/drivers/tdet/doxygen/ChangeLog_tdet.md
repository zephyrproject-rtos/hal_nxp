# TDET

## [2.5.0]

- Use FSL_FEATURE_TDET_* macros (FSL_FEATURE_TDET_HAS_ACTIVE_TAMPER,
  FSL_FEATURE_TDET_TAMPER_PIN_COUNT, FSL_FEATURE_TDET_TAMPER_INPUT_COUNT) instead of raw
  CMSIS register-presence macros for HW capability detection. Each tamper pin and tamper
  input is gated individually.
- Fixed TDET_ALL_IER_MASK / TDET_ALL_TER_MASK / TDET_ALL_LC_MASK masking off tamper inputs
  TIF8..TIF10 on devices that implement them. The masks are now
  derived from kTDET_AllRegisters, kTDET_InterruptAll and kTDET_TamperAll.
- Fixed include-order defect where the local TDET_HAS_ACTIVE_TAMPER macro was defined in
  fsl_tdet.c after fsl_tdet.h had already been parsed, so the active tamper declarations
  (TDET_ActiveTamperSetConfig, kTDET_ActiveTamper0/1, kTDET_PinDirection) were always
  compiled out and were never visible to consumers of fsl_tdet.h. The local macro is
  removed; all gates now use FSL_FEATURE_TDET_HAS_ACTIVE_TAMPER.

## [2.4.0]

- Added support for MIMXRT2663.

## [2.3.3]

- Fix MISRA and CERT-C findings.

## [2.3.2]

- New Features
  - Added common IRQ handler entry TDET_DriverIRQHandler.

## [2.3.1]

- Added support for KW43 device.

## [2.3.0]

- Added enum for TIF10.

## [2.2.0]

- Added support for chips without active tamper pins.

## [2.1.1]

- Added clearing SR_TAF and SR_DTF into TDET_Init().
  - Fix typo in kTDET_ClockType64Hz comment.

## [2.1.0]

- Added setting of disabling prescaler on tamper event into TDET_SetConfig() and TDET_GetDefaultConfig functions.

## [2.0.0]

- Initial version.
