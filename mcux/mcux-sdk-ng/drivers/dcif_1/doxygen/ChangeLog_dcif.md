# DCIF

## [2.1.0]

### New Features

- Added per-layer AXI read transaction size (T_SIZE) and payload size (P_SIZE) configuration.
- Added `DCIF_GetLayerDefaultConfig` with the reference manual's recommended 256-byte
  transactions and 256-byte payload.
  Applications can select the payload size according to the panel and memory workload.

## [2.0.0]

- Initial version.
