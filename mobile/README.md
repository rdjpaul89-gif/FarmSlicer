# Open Print Studio Mobile

This folder contains the first mobile companion prototype for Open Print Studio.

## Current preview

Open `prototype.html` in a browser or on a phone to explore the responsive UI. It uses the agreed orange-and-neutral identity:
- Brand orange: `#FF7A1A`
- Charcoal surfaces and neutral grey panels
- White primary text and muted grey secondary text
- No teal or turquoise accents

The prototype includes Home, Printer details, Files, Printer Farm and Notifications views. The printer names, progress, temperatures and file names are illustrative sample data. The controls are deliberately demo-only and do not send commands to any printer.

## Planned implementation

1. Build a native iOS/Android client.
2. Add secure local-network pairing with an Open Print Studio Hub on the Windows PC.
3. Discover and display the printers already configured in Open Print Studio.
4. Add capability-aware status, camera, temperature, movement, pause/resume and stop controls.
5. Keep remote access out of the first release; review a secure remote-access design only after local operation is tested.

## Safety and integration notes

- Never expose printer control ports directly to the public internet.
- Require explicit pairing and authenticated local connections.
- Only show controls supported by each printer/firmware integration.
- Require confirmation for destructive actions such as stopping a print.
- Do not assume every printer uses the same protocol.
