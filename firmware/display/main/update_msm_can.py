"""Resolve the latest published MSM_CAN release for the display build."""

import json
import sys
from io import BytesIO
from pathlib import Path
from urllib.request import urlopen
from zipfile import BadZipFile, ZipFile


REPOSITORY = "https://api.github.com/repos/ManchesterStingerMotorsports/MSM_CAN"
SOURCES = ("MSM_CAN.cpp", "MSM_CAN.hpp")


def download(url):
    with urlopen(url, timeout=20) as response:
        return response.read()


def update(directory):
    release = json.loads(download(f"{REPOSITORY}/releases/latest"))
    tag = release["tag_name"]
    stamp = directory / "release.txt"
    if (stamp.is_file() and stamp.read_text(encoding="utf-8") == tag
            and all((directory / name).is_file() for name in SOURCES)):
        print(f"MSM_CAN {tag} (latest, cached)")
        return

    with ZipFile(BytesIO(download(release["zipball_url"]))) as archive:
        root = archive.namelist()[0].split("/", 1)[0]
        sources = {name: archive.read(f"{root}/main/{name}") for name in SOURCES}

    directory.mkdir(parents=True, exist_ok=True)
    # Invalidate the cache before replacing either file so an interrupted
    # update cannot leave a mix of releases marked as complete.
    stamp.unlink(missing_ok=True)
    for name, content in sources.items():
        (directory / name).write_bytes(content)
    stamp.write_text(tag, encoding="utf-8")
    print(f"MSM_CAN {tag} (latest, downloaded)")


if __name__ == "__main__":
    try:
        update(Path(sys.argv[1]))
    except (OSError, ValueError, KeyError, BadZipFile) as error:
        sys.exit(f"Cannot update MSM_CAN from the latest GitHub release: {error}")
