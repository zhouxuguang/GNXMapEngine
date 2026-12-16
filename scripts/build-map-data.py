"""Package existing image and terrain tile directories for a map-data release."""

import argparse
import hashlib
import os
from pathlib import Path
from tempfile import TemporaryDirectory
import zipfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', required=True, type=Path, help='Root of the JPEG tile tree')
    parser.add_argument('--terrain', required=True, type=Path, help='Root of the DEM tile tree')
    parser.add_argument('output', type=Path, help='Output ZIP path')
    options = parser.parse_args()

    layers = (('image', options.image.resolve(), '.jpg'),
              ('terrain', options.terrain.resolve(), '.terrain'))
    for layer, root, suffix in layers:
        for hemisphere in ('0', '1'):
            if not (root / '0' / hemisphere / f'0{suffix}').is_file():
                parser.error(f'{layer} is missing the root tile for hemisphere {hemisphere}: {root}')

    output = options.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix='.map-data-', dir=output.parent) as staging:
        archive_path = Path(staging) / output.name
        with zipfile.ZipFile(archive_path, 'w', zipfile.ZIP_DEFLATED, compresslevel=3) as archive:
            for layer, root, suffix in layers:
                count = 0
                for tile in sorted(root.rglob(f'*{suffix}')):
                    relative = tile.relative_to(root)
                    if (tile.is_file() and len(relative.parts) == 3
                            and all(part.isdecimal() for part in relative.parts[:2])
                            and tile.stem.rstrip('.').isdecimal()):
                        archive.write(tile, (Path(layer) / relative).as_posix())
                        count += 1
                print(f'Packed {count} {layer} tiles', flush=True)

        with archive_path.open('rb') as archive:
            digest = hashlib.file_digest(archive, 'sha256').hexdigest()
        checksum = archive_path.with_suffix(f'{output.suffix}.sha256')
        checksum.write_text(f'{digest}  {output.name}\n', encoding='ascii')
        os.replace(archive_path, output)
        os.replace(checksum, output.with_suffix(f'{output.suffix}.sha256'))
    print(f'{output} ({output.stat().st_size:,} bytes)')


if __name__ == '__main__':
    main()
