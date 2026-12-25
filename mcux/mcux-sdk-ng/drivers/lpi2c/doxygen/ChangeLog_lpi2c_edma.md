# LPI2C_EDMA

## [2.4.10]

- Bug Fixes
  - Fixed ISR dispatch corruption when multiple LPI2C instances use different transfer modes (IRQ and EDMA) simultaneously.

## [2.4.9]

- Bug Fixes
  - Fixed CERT-C issues.
  - Fixed MISRA issues.

## [2.4.8]

- Bug Fixes
  - Fixed MISRA 10.6 and 14.3 issues.

## [2.4.7]

- Bug Fixes
  - Fixed incorrect TX FIFO size (maxTxFifo) in LPI2C_MasterTransferEDMA() and LPI2C_MasterTransferEdmaHandleIRQ().

## [2.4.6]

- Bug Fixes
  - Fixed static analysis identified issues.

## [2.4.5]

- Improvements
  - Added condition to IRQ handler to check whether the interrupt is enabled - kLPI2C_MasterTxReadyFlag.

## [2.4.4]

- Improvements
  - Added support for 2KB data transfer

## [2.4.3]

- Improvements
  - Added support for separated IRQ handlers.

## [2.4.2]

- Improvements
  - Add EDMA ext API to accommodate more types of EDMA.

## [2.4.1]

- Refer LPI2C driver change log 2.0.0 to 2.4.1
