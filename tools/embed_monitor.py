#!/usr/bin/env python3
"""Embed configurator/dji_monitor.html into firmware/c3_tx_dji/monitor_page.h.

The TX serves this page from flash at http://192.168.4.1/ when you join its
Wi-Fi access point (BLIP-TX / blip1234), so calibration and the monitor work
without a USB cable.

Run after every change to configurator/dji_monitor.html:
    python3 tools/embed_monitor.py
"""

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "configurator" / "dji_monitor.html"
DST = ROOT / "firmware" / "c3_tx_dji" / "monitor_page.h"
DELIM = "BLIPHTML"


def main() -> None:
    html = SRC.read_text(encoding="utf-8")
    if f"){DELIM}\"" in html:
        raise SystemExit(f"dji_monitor.html contains the raw-string terminator ){DELIM}\"")
    header = (
        "// Auto-generated from configurator/dji_monitor.html — do not edit by hand.\n"
        "// Regenerate with: python3 tools/embed_monitor.py\n"
        "#pragma once\n\n"
        f'static const char INDEX_HTML[] PROGMEM = R"{DELIM}({html}){DELIM}";\n'
    )
    DST.write_text(header, encoding="utf-8")
    print(f"wrote {DST.relative_to(ROOT)} ({len(header)} bytes)")


if __name__ == "__main__":
    main()
