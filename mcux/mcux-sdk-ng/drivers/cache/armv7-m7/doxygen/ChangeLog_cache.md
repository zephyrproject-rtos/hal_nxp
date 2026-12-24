# CACHE ARMv7-M7

## [2.0.7]

- Other Changes
  - Updated the Kconfig help, doxygen and comments: the driver also covers the Cortex-M85 L1 cache,
    and the unified cache APIs do not maintain the LLC.

## [2.0.6]

- Bug Fixes
  - Fix cache invalidate range function issue to prevent address overflow.

## [2.0.5]

- Bug Fixes
  - Fixed cache operations to handle zero size and overflow in invalidate/clean functions

## [2.0.4]

- Bug Fixes
  - Fixed doxygen issue.

## [2.0.3]

- Improvements
  - Deleted redundancy code about calculating cache clean/invalidate size and address aligns.

## [2.0.2]

- Bug Fixes
  - Fixed violation of MISRA C-2012 Rule 10.1, 10.3 and 10.4.

## [2.0.1]

- Bug Fixes
  - Fixed cache size issue in L2CACHE_GetDefaultConfig API.

## [2.0.0]

- Initial version.
