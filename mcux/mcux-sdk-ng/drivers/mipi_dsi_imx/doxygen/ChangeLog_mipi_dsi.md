# MIPI_DSI

## [2.2.0]

- New Features.
  - Add APIs to support command mode interface, guarded by feature macro.
  - Add numChunks to dsi_dpi_config_t with default value set to 1. Leaving it at 0 may
    silently drops all DPI video data downstream on some SoC.
- Bug Fixes.
  - Fixed tx_dphy_write_control() to use the passed base pointer instead of a hardcoded
    single MIPI_DSI instance.
  - Fixed DSI_PowerUp() to clear PHY_TST_CTRL0 before powering up; left uncleared, the
    PHY stays in test mode and packets are dropped.

## [2.1.2]

- Bug Fixes.
  - Removed redundant PHY_RSTZ setting in DSI_InitDphy.

## [2.1.1]

- Bug Fixes.
  - Fixed MISRA issues.
  - Fixed CERT-C issues.

## [2.1.0]

- Bug Fixes
  - Fixed typo in member of dsi_transfer_t structure. The sendDscCmd and dscCmd shall
    be sendDcsCmd and dcsCmd.

## [2.0.3]

- Improvements
  - Supported DSI_ConfigDphy api.
  - Supported DSI_EnableVpgEnMode to config the video mode pattern generator.

## [2.0.2]

- Improvements
  - More precise calculation of the values of m & n.
  - Lookup table method to obtain DPHY-related parameters based on bandwidth.

## [2.0.1]

- Bug Fixes.
  - Fixed MISRA C-2012 issues: 10.1, 10.3, 10.4, 10.8, 21.15

## [2.0.0]

- Initial version.
