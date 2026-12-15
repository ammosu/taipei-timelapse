"""Check small time steps and reversibility on quiet parts of the timeline."""
from pathlib import Path
import sys

from PIL import Image, ImageChops, ImageStat


def runs():
    for site, center in (("beimen", 2014.2863), ("dome", 2017.435), ("tpac", 2022.0397)):
        steps = [-2, -1, 0, 1, 2, 0, -2]
        years = [round(center + dt * 0.0001, 7) for dt in steps]
        files = [Path("build/stability", f"{site}_{i}.png") for i in range(len(steps))]
        yield site, years, files


def check(site, files):
    for a, b in ((0, 6), (2, 5)):
        if files[a].read_bytes() != files[b].read_bytes():
            raise ValueError(f"{site} returned a different frame on reverse seek to {files[a]}")
    previous = None
    peak_mean, peak_count = 0, 0
    for path in files[:5]:
        with Image.open(path) as image:
            if image.size != (1920, 1080):
                raise ValueError(f"expected 1920 x 1080 in {path}")
            frame = image.convert("RGB")
        if previous is not None:
            delta = ImageChops.difference(previous, frame)
            r, g, b = delta.split()
            peak = ImageChops.lighter(ImageChops.lighter(r, g), b)
            peak_mean = max(peak_mean, sum(ImageStat.Stat(delta).mean) / 3)
            peak_count = max(peak_count, sum(peak.histogram()[17:]))
        previous = frame
    print(f"{site} reverse seek OK | peak RGB MAE {peak_mean:.5f} | "
          f"max pixels with a channel delta > 16: {peak_count}")


if __name__ == "__main__":
    if sys.argv[1:] == ["list"]:
        for site, years, files in runs():
            for year, path in zip(years, files, strict=True):
                print(site, year, "streetview", path)
    elif sys.argv[1:] == ["check"]:
        for site, _, files in runs():
            check(site, files)
    else:
        sys.exit("usage: python3 tests/stability.py list|check")
