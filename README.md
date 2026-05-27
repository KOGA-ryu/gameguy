# gameguy

Clean Linux production workspace for the architecture, map, asset, terrain, and pathway generation engine.

This repo separates authored source, contracts, generated outputs, proof renders, receipts, and Dex workflow control files.

Generated outputs are disposable unless promoted by receipt.

## Repo Law

```text
source goes in source lanes
authored data goes in data lanes
generated outputs go in outputs/
proof renders go in proofs/
receipts describe output ownership
workers do not invent folder paths
```

## Current Status

This repo is a clean seed. It should receive selected source/contracts/data/workflow from the Mac prototype repo, not a full copy of the prototype repo.

## First Migration Rule

Do not copy old generated output folders by default. Copy source and authoring lanes first, then regenerate outputs on Linux.
