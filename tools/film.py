"""短片：照腳本移動鏡頭、同時推進時間。用法：film.py <執行檔> <輸出資料夾> [cinematic|simple] [preview]
cinematic：9:16，每格平均 4 個子畫格做動態模糊。
simple：4:5，像架著相機拍的縮時，鏡頭幾乎不動，時間每秒跳 10 次。"""
import calendar, datetime, math, os, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

# (秒數, 地點, [(進度, 年)], [(進度, 鏡頭xyz, 目標xyz, 視角)])；D 是拆橋第一天
D = 2016 + 37 / 366
SHOTS = [
    (4.6, 'beimen', [(0, D + 1.2 / 366), (1, D + 4.6 / 366)],
     [(0, (-13.6, 43.5, 3.4), (-5, 0, 7.5), 60), (.55, (-13, 39.5, 5), (-4, 0, 6.8), 60), (1, (-12, 35, 10.5), (-3, 0, 5), 62)]),
    (3.8, 'beimen', [(0, 1896.0), (1, 1897.5)],
     [(0, (8, 36, 1.5), (0, 0, 8.5), 58), (1, (2.6, 15, 1.9), (.2, 0, 5.2), 76)]),
    (3.6, 'dome', [(0, 2014.15), (1, 2015.05)],
     [(0, (5, -12, 16), (70, 30, 40), 80), (1, (18, 8, 25), (70, 75, 66), 78)]),
    (7.4, 'dome', [(0, 2012.4), (.46, 2015.3), (.60, 2017.45), (.86, 2019.95), (1, 2023.95)],
     [(0, (-190, -330, 250), (25, 0, 16), 50), (.5, (-30, -345, 165), (25, 0, 22), 50), (1, (95, -330, 105), (12, 0, 28), 58)]),
    (7.4, 'tpac', [(0, 2014.1), (.32, 2014.95), (.44, 2016.4), (.54, 2016.95), (.62, 2017.7), (.86, 2019.75), (1, 2022.4)],
     [(0, (83, 45, 2.3), (32, 0, 31), 72), (.5, (80, 32, 3), (33, 0, 34), 72), (1, (79, 18, 4.4), (34, 0, 37), 74)]),
    (3.6, 'beimen', [(0, 2022.2), (1, 2022.2)],
     [(0, (9, 25, 3), (0, 0, 6.5), 66), (1, (26, 60, 34), (0, 0, 3), 56)]),
]
SIMPLE = [
    (8.6, 'beimen', [(0, 1896), (.13, 1901), (.21, 1905.5), (.33, 1935), (.41, 1960), (.48, 1975.9), (.58, 1978.2), (.65, 2015.5), (.67, D + .3 / 366), (.86, D + 7 / 366), (.94, 2017.7), (1, 2019)],
     [(0, (41, -31, 31), (0, 1, 4), 45), (1, (37, -36, 30), (0, 1, 4.5), 45)]),
    (8.0, 'dome', [(0, 2012.2), (.42, 2015.35), (.52, 2017.45), (.82, 2019.95), (.93, 2023.6), (1, 2023.95)],
     [(0, (175, -385, 205), (28, 0, 14), 35), (1, (196, -352, 192), (28, 0, 18), 35)]),
    (7.4, 'tpac', [(0, 2010), (.14, 2012.3), (.42, 2014.9), (.52, 2016.6), (.66, 2017.75), (.88, 2019.75), (.96, 2022.2), (1, 2022.4)],
     [(0, (152, 23, 53), (16, -2, 25), 40), (1, (146, 16, 50), (16, -2, 25.5), 40)]),
]
NAMES = {'beimen': '北門', 'dome': '大巨蛋', 'tpac': '北藝中心'}


def ease(x):  # 頭尾稍微慢、中段維持速度
    return x + .5 * (x * x * (3 - 2 * x) - x)


def linear(keys, x):
    for a, b in zip(keys, keys[1:]):
        if x <= b[0]:
            return a[1] + (b[1] - a[1]) * (x - a[0]) / (b[0] - a[0])
    return keys[-1][1]


def spline(keys, x):  # 通過各點的平滑曲線
    t = [k[0] for k in keys]
    v = [np.array([*k[1], *k[2], k[3]], float) for k in keys]
    if len(keys) == 2:
        return v[0] + (v[1] - v[0]) * x
    n = len(keys)
    m = [(v[min(i + 1, n - 1)] - v[max(i - 1, 0)]) / (t[min(i + 1, n - 1)] - t[max(i - 1, 0)]) for i in range(n)]
    i = max(i for i in range(n - 1) if t[i] <= x)
    h = t[i + 1] - t[i]; s = (x - t[i]) / h
    return (v[i] * (2*s**3 - 3*s*s + 1) + m[i] * h * (s**3 - 2*s*s + s) + v[i+1] * (3*s*s - 2*s**3) + m[i+1] * h * (s**3 - s*s))


def stamp(y):
    d = datetime.date(int(y), 1, 1) + datetime.timedelta(int((y - int(y)) * (366 if calendar.isleap(int(y)) else 365) + 1e-6))
    return d


def main():
    exe, out = sys.argv[1:3]; preview = 'preview' in sys.argv; simple = 'simple' in sys.argv
    shots = SIMPLE if simple else SHOTS; W, H = (1080, 1350) if simple else (1080, 1920)
    fps, sub, size = (3, 1, (W // 3, H // 3)) if preview else (30, 1 if simple else 4, (W, H))
    raw = os.path.join(out, 'raw'); os.makedirs(raw, exist_ok=True)
    lines, frames = [], []
    for k, (sec, site, years, cams) in enumerate(shots):
        n = round(sec * fps)
        for i in range(n):
            for j in range(sub):
                x = min(1, (i + (j / sub * .6 if sub > 1 else 0)) / max(1, n - 1)); y = linear(years, (i - i % 3) / max(1, n - 1) if simple and not preview else x); c = spline(cams, ease(x))
                lines.append(f"{site} {y:.7f} {' '.join(f'{q:.4f}' for q in c)} {raw}/{len(lines):06d}.png")
            frames.append((k, i, n, site, linear(years, (i - i % 3 if simple else i) / max(1, n - 1))))
    lst = os.path.join(out, 'list.txt'); open(lst, 'w').write('\n'.join(lines) + '\n')
    subprocess.run([exe, '--film', lst, '--size', f'{size[0]}x{size[1]}', '--clean'] + (['--ssaa'] if simple else []), check=True, stderr=open(os.path.join(out, 'log.txt'), 'w'), stdout=subprocess.DEVNULL)
    if preview:
        c = 12; w, h = 180, 180 * H // W; sheet = Image.new('RGB', (c * w, -(-len(frames) // c) * h))
        for i in range(len(frames)):
            sheet.paste(Image.open(f'{raw}/{i:06d}.png').convert('RGB').resize((w - 2, h - 2)), (i % c * w, i // c * h))
        sheet.save(os.path.join(out, 'sheet.jpg'), quality=88); return
    font = lambda s, b='Bold': ImageFont.truetype(f'/usr/share/fonts/opentype/noto/NotoSansCJK-{b}.ttc', s, index=3)
    big, small, title = font(96), font(44, 'Medium'), font(120)
    ff = subprocess.Popen(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', f'{W}x{H}', '-r', str(fps), '-i', '-',
                           '-c:v', 'libx264', '-crf', '17', '-preset', 'slow', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', os.path.join(out, 'film.mp4')], stdin=subprocess.PIPE)
    shade = np.ones((1920, 1, 1), np.float32); g = np.clip((np.arange(1920) - 1330) / 590, 0, 1); shade[:, 0, 0] = 1 - .55 * g * g * (3 - 2 * g)
    plain, tiny = font(46, 'Medium'), font(34, 'Regular')
    for f, (k, i, n, site, y) in enumerate(frames):
        if simple:
            im = Image.open(f'{raw}/{f:06d}.png').convert('RGB'); d = ImageDraw.Draw(im)
            for dx, c in ((2, (0, 0, 0)), (0, (255, 255, 255))):
                d.text((56 + dx, H - 62 + dx), NAMES[site], font=tiny, fill=c, anchor='ls')
                d.text((56 + d.textlength(NAMES[site], font=tiny) + 18 + dx, H - 62 + dx), f'{int(y)}', font=plain, fill=c, anchor='ls')
            ff.stdin.write(im.tobytes()); continue
        a = np.zeros((1920, 1080, 3), np.float32)
        for j in range(sub):
            a += np.asarray(Image.open(f'{raw}/{f * sub + j:06d}.png').convert('RGB'), np.float32) / sub
        im = Image.fromarray(np.clip(a * shade + .5, 0, 255).astype(np.uint8)); d = ImageDraw.Draw(im)
        last = k == len(shots) - 1
        if last:
            d.text((540, 1610), '台北時光機', font=title, fill='white', anchor='mm')
        else:
            t = stamp(y); day = k == 0
            d.text((72, 1590), NAMES[site], font=small, fill=(255, 214, 150), anchor='ls')
            d.text((72, 1700), f'{t.year}', font=big, fill='white', anchor='ls')
            d.text((72 + d.textlength(f'{t.year}', font=big) + 24, 1700), f'{t.month:02d} 月' + (f' {t.day:02d} 日' if day else ''), font=small, fill='white', anchor='ls')
        ff.stdin.write(im.tobytes())
    ff.stdin.close(); sys.exit(ff.wait())


main()
