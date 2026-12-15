"""Rebuild the local preview sheets with identical dates and views in each pair."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

def sheet(name, rows, width):
    height = width * 9 // 16
    result = Image.new("RGB", (4 * (width + 4) - 4, len(rows) * (height + 4) - 4), (24, 26, 30))
    for y, (site, dates, cameras) in enumerate(rows):
        for x, (date, camera) in enumerate(zip(dates, cameras, strict=True)):
            with Image.open(Path("out/final", f"{site}_{date}_{camera}.png")) as image:
                image.thumbnail((width, height))
                result.paste(image, (x * (width + 4), y * (height + 4)))
    result.save(Path("out", name + ".jpg"), quality=93)

def rounds():
    pairs = [
        "beimen_1895-07-01_aerial",
        "beimen_1934-04-15_street",
        "beimen_2012-05-15_streetview",
        "beimen_2016-02-09_aerial",
        "beimen_2022-03-15_streetview",
        "dome_2012-09-15_aerial",
        "dome_2015-01-15_streetview",
        "dome_2015-12-15_aerial",
        "dome_2017-11-27_aerial",
        "dome_2022-10-15_streetview",
        "dome_2023-12-02_aerial",
        "tpac_2009-04-15_aerial",
        "tpac_2016-06-15_aerial",
        "tpac_2019-08-15_streetview",
        "tpac_2022-01-15_street",
        "tpac_2022-01-15_aerial",
    ]
    width, height, head, gap = 1088, 612, 76, 6
    background = (16, 28, 36)
    result = Image.new("RGB", (2 * width + gap, head + len(pairs) * (height + gap)), background)
    font = ImageFont.truetype("/usr/share/fonts/opentype/noto/NotoSansCJK-Medium.ttc", 32, index=3)
    draw = ImageDraw.Draw(result)
    for col, (title, folder) in enumerate([("第二輪", "build/r3/orig"), ("第三輪", "out/final")]):
        x = col * (width + gap)
        color = "#ffdb9c" if col else "#dde6eb"
        draw.text((x + width//2, head//2-3), title, font=font, fill=color, anchor="mm")
        draw.rectangle((x, head - 4, x + width - 1, head - 1), fill=color)
        for row, label in enumerate(pairs):
            with Image.open(Path(folder, label + ".png")) as image:
                assert image.size == (1920, 1080)
                frame = image.resize((width, height), Image.Resampling.LANCZOS)
                result.paste(frame, (x, head + row * (height + gap)))
    result.save("out/r2_vs_r3.jpg", quality=94, subsampling=0)

if __name__ == "__main__":
    sheet("overview", [
        ("beimen", ["1895-07-01", "2014-04-15", "2016-02-09", "2022-03-15"], ["aerial","streetview","aerial","streetview"]),
        ("dome", ["2014-04-15", "2015-12-15", "2017-11-27", "2023-12-02"], ["streetview","aerial","aerial","aerial"]),
        ("tpac", ["2009-04-15", "2016-06-15", "2019-08-15", "2022-01-15"], ["aerial","aerial","streetview","street"])
    ], 640)
    days = [f"2016-02-{day:02d}" for day in range(7, 14)] + ["2016-07-15"]
    sheet("beimen-week", [("beimen", days[i:i+4], ["aerial"]*4) for i in (0, 4)], 512)
    if Path("build/r3/orig").is_dir():
        rounds()
