# SPDIF

## [2.0.12]

- Bug Fixes
  - Fixed SPDIF_Init() configuring the TXAUTOSYNC bit from `isRxAutoSync`; it now
    uses `isTxAutoSync`, so Tx auto-sync can be configured independently of Rx.

## [2.0.11]

- Bug Fixes
  - Fixed MSG NULL_FIELD findings by adding buffer NULL guards in the Tx/Rx
    interrupt transfer handlers to prevent NULL pointer dereferences.

## [2.0.10]

- Improvements
  - Added `SPDIF_CopyRxChannelStatusToTx()` to share the interrupt transfer channel-status copy flow with the SPDIF_XCVR driver.

## [2.0.9]

- New Features
  - Added common IRQ handler entry SPIDIF_CommonDriverIRQHandler.

## [2.0.8]

- Bug fixes
  - Fixed MSG cert int30-c and int31-c findings

## [2.0.7]

- Improvements
  - Add feature macro FSL_FEATURE_SPDIF_HAS_NO_SIC_REGISTER to handle nonexistent SIC register.

## [2.0.6]

- Bug Fixes
  - Fixed the Q/U channel interrupt enabled unexpectly while Q/U transfer pointer is NULL.

## [2.0.5]

- Bug Fixes
  - Fixed violations of MISRA C-2012 rule 11.3.

## [2.0.4]

- Bug Fixes
  - Added udata/qdata buffer address validation in driver IRQ handler to ensure that NULL pointer dereferences do not occur.

## [2.0.3]

- Bug Fixes
  - MISRA C-2012 issue fixed: rule 10.3, 10.4, and 14.4.

## [2.0.2]

- Bug Fixes
  - Corrected operator used for size value assertion in
    SPDIF_ReadBlocking/SPDIF_WriteBlocking.

## [2.0.1]

- Bug Fixes
  - Corrected the feature macro name used to define s_edmaPrivateHandle.

## [2.0.0]

- Initial version.
