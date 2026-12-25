# EDMA

## [2.10.16]

- Improvements
  - Added the feature `FSL_FEATURE_EDMA_HAS_TCD_32BIT_ACCESS_ONLY` /
    `FSL_FEATURE_EDMA_INSTANCE_HAS_TCD_32BIT_ACCESS_ONLYn` for eDMA instances whose TCD only takes
    32-bit accesses (a 16-bit access is a bus error and a 16-bit write clears the other half of the
    word). Every access to a 16-bit TCD field (SOFF, ATTR, DOFF, CITER, CSR, BITER) that knows the
    instance goes through `EDMA_TCD_SET16` / `EDMA_TCD_GET16`, which access the field as part of its
    32-bit word on such an instance. Without the feature the accesses are the same 16-bit ones as before.
  - `kEDMA_PrivilegedAccessLevel`, `kEDMA_MasterId` and `EDMA_SetChannelProtectionLevel()` are only
    defined when the register header has the `CH_SBR` PAL and MID fields.

## [2.10.15]

- Bug Fixes
  - Fixed channel-link masks for eDMA4/eDMA5 (64-channel): widened BITER/CITER ELINKYES LINKCH
    from 5 bits (0x3E00U) to 6 bits (0x7E00U) and CSR MAJORLINKCH from 5 bits (0x1F00U) to
    6 bits (0x3F00U), so channels 32–63 are no longer truncated when linking.

## [2.10.14]

- Improvements
  - Applied ERRATA 52315.

## [2.10.13]

- Improvements
  - Introduced the version-neutral name `driver.edma_unified` for the unified eDMA
    driver (which serves the eDMA3/eDMA4/eDMA5 IP versions), renamed the driver
    directory to `drivers/edma_unified`, and set `FSL_COMPONENT_ID` to
    `platform.drivers.edma_unified`. The previous `driver.edma4` Kconfig component
    and the `FSL_EDMA_DRIVER_EDMA4` macro are retained as deprecated aliases, so
    existing projects (including the shipped eDMA examples) keep building without
    changes; new projects should use `driver.edma_unified` / `FSL_EDMA_DRIVER_UNIFIED`.
    The C API, `edma_handle_t`, registers, and the IP-specific `edma4_*`/`edma5_*`
    TCD identifiers are unchanged.

## [2.10.12]

- Bug Fixes
  - Fixed dynamic scatter/gather mid-flight submit on eDMA4/eDMA5: resolve the TCD link in software
    under a quiescent fence, since these IPs removed the CSR[ESG] read-back coherency model.

## [2.10.11]

- Bug Fixes
  - Fixed CERT INT31-C and CERT INT30-C violations in edma4 driver.

## [2.10.10]

- Bug Fixes
  - Fixed `EDMA_StartTransfer` could read an incorrect address when checking the channelmux status, 
    potentially causing a hard fault issue.

## [2.10.9]

- Bug Fixes
  - Add new api EDMA_TcdInit to avoid destroying code logic
    by reordering blocks in the toolchain.

## [2.10.8]

- Bug Fixes
  - Fixed coverity issues with CERT INT30-C, CERT INT31-C compliance.
  - Fixed incorrect enabling of preemption capability issue.

## [2.10.7]

- Improvements
  - Add condition to fix build warnings(array subscript 4 is above array bounds of 'edma_handle_t *[4][64]')
- Bug Fixes
  - Fixed the EDMA header index retrieval error caused by done bit calculation mistake issue.

## [2.10.6]

- Improvements
  - Add macro FSL_FEATURE_EDMA_HAS_EDMA_TCD_CLOCK_ENABLE to enable tcd clocks in EDMA_Init function.

## [2.10.5]

- Bug Fixes
  - Fixed memory convert would convert NULL as zero address issue.

## [2.10.4]

- Improvements
  - Add new MP register macros to ensure compatibility with different devices.
  - Add macro DMA_CHANNEL_ARRAY_STEPn to adapt to complex addressing of edma tcd registers.

## [2.10.3]

- Bug Fixes
  - Clear interrupt status flags in EDMA_CreateHandle to avoid triggering interrupt by mistake.

## [2.10.2]

- Bug Fixes
  - Fixed violations of the MISRA C-2012 rules 10.3.

## [2.10.1]

- Bug Fixes
  - Fixed EDMA_GetRemainingMajorLoopCount may return wrong value issue.
  - Fixed violations of the MISRA C-2012 rules 13.5, 10.4.

## [2.10.0]

- Improvements
  - Modify the structures edma_core_mp_t, edma_core_channel_t, edma_core_tcd_t to adapt to edma5.
  - Add TCD register macro to facilitate confirmation of tcd type.
  - Modfiy the mask macro to a fixed value.
  - Add EDMA_TCD_TYPE macro to determine edma tcd type.
  - Add extension API to the following API to determine edma tcd type.
    - EDMA_ConfigChannelSoftwareTCD -> EDMA_ConfigChannelSoftwareTCDExt
    - EDMA_TcdReset -> EDMA_TcdResetExt
    - EDMA_TcdSetTransferConfig -> EDMA_TcdSetTransferConfigExt
    - EDMA_TcdSetMinorOffsetConfig -> EDMA_TcdSetMinorOffsetConfigExt
    - EDMA_TcdSetChannelLink -> EDMA_TcdSetChannelLinkExt
    - EDMA_TcdSetBandWidth -> EDMA_TcdSetBandWidthExt
    - EDMA_TcdSetModulo -> EDMA_TcdSetModuloExt
    - EDMA_TcdEnableAutoStopRequest -> EDMA_TcdEnableAutoStopRequestExt
    - EDMA_TcdEnableInterrupts -> EDMA_TcdEnableInterruptsExt
    - EDMA_TcdDisableInterrupts -> EDMA_TcdDisableInterruptsExt
    - EDMA_TcdSetMajorOffsetConfig -> EDMA_TcdSetMajorOffsetConfigExt

## [2.9.2]

- Improvements
  - Remove tcd alignment check in API that is low level and does not necessarily use scather/gather mode.

## [2.9.1]

- Bug Fixes
  - Deinit channel request source before set channel mux.

## [2.9.0]

- Improvements
  - Release peripheral from reset if necessary in init function.
- Bug Fixes
  - Fixed the variable type definition error issue.
  - Fixed doxygen warning.
  - Fixed violations of MISRA C-2012 rule 18.1.

## [2.8.1]

- Bug Fixes
  - Fixed violations of the MISRA C-2012 rules 10.3

## [2.8.0]

- Improvements
  - Added feature FSL_FEATURE_EDMA_HAS_NO_CH_SBR_SEC to separate DMA without SEC bitfield.

## [2.7.1]

- Bug Fixes
  - Fixed violations of MISRA C-2012 rule 10.3, 10.4, 11.6, 11.8, 14.3,.

## [2.7.0]

- Improvements
  - Use more accurate DMA instance based feature macros.
- New Features
  - Add new APIs EDMA_PrepareTransferTCD and EDMA_SubmitTransferTCD, which support
    EDMA transfer using TCD.

## [2.6.0]

- Improvements
  - Modify the type of parameter channelRequestSource from dma_request_source_t to int32_t in the EDMA_SetChannelMux.

## [2.5.3]

- Bug Fixes
  - Fixed violations of MISRA C-2012 rule 10.3, 10.4, 11.6, 20.7, 12.2, 20.9, 5.3, 10.8, 8.4, 9.3.

## [2.5.2]

- Improvements
  - Applied ERRATA 51327.

## [2.5.1]

- Bug Fixes
  - Fixed the EDMA_ResetChannel function cannot reset channel DONE/ERROR status.

## [2.5.0]

- Improvements
  - Added feature FSL_FEATURE_EDMA_HAS_NO_SBR_ATTR_BIT to separate DMA without ATTR bitfield.
  - Added api EDMA_GetChannelSystemBusInformation to gets the channel identification and attribute information on the system bus interface.
- Bug Fixes
  - Fixed the ESG bit not set in scatter gather mode issue.
  - Fixed the DREQ bit configuration missed in single transfer issue.
  - Cleared the interrupt status before invoke callback to avoid miss interrupt issue.
  - Removed disableRequestAfterMajorLoopComplete from edma_transfer_config_t structure as driver will handle it.
  - Fixed the channel mux configuration not compatible issue.
  - Fixed the out of bound access in function EDMA_DriverIRQHandler.

## [2.4.4]

- Bug Fixes
  - Fixed comments by replacing STCD with TCD
  - Fixed the TCD overwrite issue when submit transfer request in the callback if there is a active TCD in hardware.

## [2.4.3]

- Improvements
  - Added FSL_FEATURE_MEMORY_HAS_ADDRESS_OFFSET to convert the address between system mapped address and dma quick access address.
- Bug Fixes
  - Fixed the wrong tcd done count calculated in first TCD interrupt for the non scatter gather case.

## [2.4.2]

- Bug Fixes
  - Fixed the wrong tcd done count calculated in first TCD interrupt by correct the initial value of the header.
  - Fixed violations of MISRA C-2012 rule 10.3, 10.4.

## [2.4.1]

- Bug Fixes
  - Added clear CITER and BITER registers in EDMA_AbortTransfer to make sure the TCD registers in a correct state for next
    calling of EDMA_SubmitTransfer.
  - Removed the clear DONE status for ESG not enabled case to aovid DONE bit cleared unexpectedly.

## [2.4.0]

- Improvements
  - Added api EDMA_EnableContinuousChannelLinkMode to support continuous link mode.
  - Added apis EDMA_SetMajorOffsetConfig/EDMA_TcdSetMajorOffsetConfig to support major loop address offset feature.
  - Added api EDMA_EnableChannelMinorLoopMapping for minor loop offset feature.
  - Removed the reduntant IRQ Handler in edma driver.

## [2.3.2]

- Improvements
  - Fixed HIS ccm issue in function EDMA_PrepareTransferConfig.
  - Fixed violations of MISRA C-2012 rule 11.6, 10.7, 10.3, 18.1.
- Bug Fixes
  - Added ACTIVE & BITER & CITER bitfields to determine the channel status to fixed the issue of the transfer request cannot submit by function EDMA_SubmitTransfer when channel is idle.

## [2.3.1]

- Improvements
  - Added source/destination address alignment check.
  - Added driver IRQ handler support for multi DMA instance in one SOC.

## [2.3.0]

- Improvements
  - Added new api EDMA_PrepareTransferConfig to allow different configurations of width and offset.
- Bug Fixes
  - Fixed violations of MISRA C-2012 rule 10.4, 10.1.
  - Fixed the Coverity issue regarding out-of-bounds write.

## [2.2.0]

- Improvements
  - Added peripheral-to-peripheral support in EDMA driver.

## [2.1.9]

- Bug Fixes
  - Fixed MISRA issue: Rule 10.7 and 10.8 in function EDMA_DisableChannelInterrupts and EDMA_SubmitTransfer.
  - Fixed MISRA issue: Rule 10.7 in function EDMA_EnableAsyncRequest.

## [2.1.8]

- Bug Fixes
  - Fixed incorrect channel preemption base address used in
    EDMA_SetChannelPreemptionConfig API which causes incorrect configuration of the channel
    preemption register.

## [2.1.7]

- Bug Fixes
  - Fixed incorrect transfer size setting.
    - Added 8 bytes transfer configuration and feature for RT series;
    - Added feature to support 16 bytes transfer for Kinetis.
  - Fixed the issue that EDMA_HandleIRQ would go to incorrect branch
    when TCD was not used and callback function not registered.

## [2.1.6]

- Bug Fixes
  - Fixed KW3X MISRA Issue.
    - Rule 14.4, 10.8, 10.4, 10.7, 10.1, 10.3, 13.5, and 13.2.
- Improvements
  - Cleared the IRQ handler unavailable for specific platform with macro
    FSL_FEATURE_EDMA_MODULE_CHANNEL_IRQ_ENTRY_SHARED_OFFSET.

## [2.1.5]

- Improvements
  - Improved EDMA IRQ handler to support half interrupt feature.

## [2.1.4]

- Bug Fixes
  - Cleared enabled request, status during EDMA_Init for the case that EDMA is halted before reinitialization.

## [2.1.3]

- Bug Fixes
  - Added clear DONE bit in IRQ handler to avoid overwrite TCD issue.
  - Optimized above solution for the case that transfer request occurs in callback.

## [2.1.2]

- Improvements
  - Added interface to get next TCD address.
  - Added interface to get the unused TCD number.

## [2.1.1]

- Improvements
  - Added documentation for eDMA data flow when scatter/gather is implemented for the EDMA_HandleIRQ API.
  - Updated and corrected some related comments in the EDMA_HandleIRQ API and edma_handle_t struct.

## [2.1.0]

- Improvements
  - Changed the EDMA_GetRemainingBytes API into EDMA_GetRemainingMajorLoopCount due to eDMA IP limitation (see API
    comments/note for further details).

## [2.0.5]

- Improvements
  - Added pubweak DriverIRQHandler for K32H844P (16 channels shared).

## [2.0.4]

- Improvements
  - Added support for SoCs with multiple eDMA instances.
  - Added pubweak DriverIRQHandler for KL28T DMA1 and MCIMX7U5_M4.

## [2.0.3]

- Bug Fixes
  - Fixed the incorrect pubweak IRQHandler name issue, which caused re-definition build errors when client set
    his/her own IRQHandler, by changing the 32-channel IRQHandler name to DriverIRQHandler.

## [2.0.2]

- Bug Fixes
  - Fixed incorrect minorLoopBytes type definition in _edma_transfer_config struct, and defined minorLoopBytes as
    uint32_t instead of uint16_t.

## [2.0.1]

- Bug Fixes
  - Fixed the eDMA callback issue (which did not check valid status) in EDMA_HandleIRQ API.

## [2.0.0]

- Initial version.
