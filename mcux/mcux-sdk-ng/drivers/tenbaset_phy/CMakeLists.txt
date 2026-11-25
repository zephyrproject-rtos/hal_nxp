# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause

if(CONFIG_MCUX_COMPONENT_driver.tenbaset_phy)
  mcux_component_version(2.1.0)

  mcux_add_source(SOURCES fsl_tenbaset_phy.h fsl_tenbaset_phy.c)

  mcux_add_include(INCLUDES .)

endif()
