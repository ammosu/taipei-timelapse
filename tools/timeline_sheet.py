"""Combine small, unmodified --sequence renders into a chronological grid."""
import sys
from pathlib import Path
from PIL import Image

def grid(directory, output, cols=4):
    paths = sorted(Path(directory).glob('[0-9]'*6+'.png'))
    if not paths or len(paths) % cols:
        raise ValueError('expected whole rows')
    with Image.open(paths[0]) as frame:
        w, h = frame.size
    sheet = Image.new('RGB', ((w+3)*cols-3, (h+3)*(len(paths)//cols)-3), '#12222a')
    for i, path in enumerate(paths):
        with Image.open(path) as frame:
            assert path.name == f'{i:06d}.png' and frame.size == (w,h)
            sheet.paste(frame,(i%cols*(w+3),i//cols*(h+3)))
    sheet.save(output,quality=94,subsampling=0)

if __name__ == '__main__':
    grid(*sys.argv[1:])
