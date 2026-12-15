"""Rebuild the two local preview sheets from the finished stills."""
from pathlib import Path
from PIL import Image

def sheet(name, rows, width):
    height = width * 9 // 16
    result = Image.new("RGB", (4 * (width + 4) - 4, len(rows) * (height + 4) - 4), (24, 26, 30))
    for y, (site, dates, cameras) in enumerate(rows):
        for x, (date, camera) in enumerate(zip(dates, cameras, strict=True)):
            with Image.open(Path("out/final", f"{site}_{date}_{camera}.png")) as image:
                image.thumbnail((width, height))
                result.paste(image, (x * (width + 4), y * (height + 4)))
    result.save(Path("out", name + ".jpg"), quality=93)

if __name__ == "__main__":
    views = ["street", "aerial", "aerial", "street"]
    sheet("overview", [
        ("beimen", ["1895-07-01", "2014-04-15", "2016-02-09", "2022-03-15"], views),
        ("dome", ["2014-04-15", "2015-12-15", "2017-11-27", "2023-12-02"], views),
        ("tpac", ["2014-08-28", "2016-06-15", "2019-08-15", "2022-01-15"], views)
    ], 640)
    days = [f"2016-02-{day:02d}" for day in range(7, 14)] + ["2016-07-15"]
    sheet("beimen-week", [("beimen", days[i:i+4], ["aerial"]*4) for i in (0, 4)], 512)
