# Copyright 2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause

#### device spepcific drivers
include(${SdkRootDirPath}/devices/arm/device_header_multicore_cstartup.cmake)

# middlewares and components
include(${SdkRootDirPath}/devices/arm/shared.cmake)

# common configuration
include(${SdkRootDirPath}/arch/arm/configuration/RT.cmake)

# The NSS core has no access to the CGU: the CSS sets up the NSS clocks, so the
# peripheral drivers built for this core leave their clocks alone.
mcux_add_macro(CC "-DFSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL=1")
