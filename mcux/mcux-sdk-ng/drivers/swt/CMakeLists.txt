# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause

if(CONFIG_MCUX_COMPONENT_driver.swt)
    mcux_component_version(2.1.3)

    mcux_add_source(SOURCES fsl_swt.c fsl_swt.h)

    mcux_add_include(INCLUDES .)

endif()
