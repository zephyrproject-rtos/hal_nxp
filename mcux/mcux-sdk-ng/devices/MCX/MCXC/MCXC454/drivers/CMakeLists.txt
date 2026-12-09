# Copyright 2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

if (CONFIG_MCUX_COMPONENT_driver.clock)
    mcux_add_source(SOURCES fsl_clock.c fsl_clock.h)
    mcux_add_include(INCLUDES .)
endif()

if (CONFIG_MCUX_COMPONENT_driver.reset)
    mcux_add_source(SOURCES fsl_reset.c fsl_reset.h)
    mcux_add_include(INCLUDES .)
endif()
