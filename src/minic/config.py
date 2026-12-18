"""Paths. Override with MINIC_COURSES / MINIC_WORK / MINIC_DATA."""

import os
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
COURSES_DIR = Path(os.environ.get("MINIC_COURSES", REPO / "courses"))
WORK_DIR = Path(os.environ.get("MINIC_WORK", Path.home() / "minic-work"))
DATA_DIR = Path(os.environ.get("MINIC_DATA", Path.home() / ".local/share/minic"))
