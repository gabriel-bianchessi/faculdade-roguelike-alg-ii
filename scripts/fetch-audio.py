#!/usr/bin/env python3
"""Baixa a selecao CC0 de Kenney pelo espelho publico CC0 Sounds."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from urllib.request import urlopen
import hashlib

ROOT = Path(__file__).resolve().parents[1] / 'resources' / 'audio'
FILES = {
    'rpg': ('kenney_rpgaudio', ['knifeSlice.ogg', 'knifeSlice2.ogg', 'metalLatch.ogg',
        'chop.ogg', 'handleCoins.ogg', 'doorOpen_1.ogg', 'metalClick.ogg']),
    'digital': ('kenney_digitalaudio', ['laser1.ogg', 'laser5.ogg', 'phaseJump1.ogg',
        'lowDown.ogg', 'highUp.ogg', 'phaseJump3.ogg']),
    'interface': ('kenney_interfacesounds', ['confirmation_004.ogg', 'error_004.ogg', 'click_001.ogg']),
}

def download(entry):
    folder, collection, name = entry
    url = f'https://cc0-sounds.exi.software/sounds/{collection}/Audio/{name}'
    data = urlopen(url, timeout=30).read()
    if not data.startswith(b'OggS'):
        raise ValueError('Arquivo nao e Ogg Vorbis: ' + url)
    target = ROOT / folder / name
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(data)
    return f'{hashlib.sha256(data).hexdigest()}  {folder}/{name}'

if __name__ == '__main__':
    entries = [(folder, collection, name) for folder, (collection, names) in FILES.items() for name in names]
    with ThreadPoolExecutor(max_workers=4) as pool:
        hashes = list(pool.map(download, entries))
    (ROOT / 'SHA256SUMS').write_text('\n'.join(hashes) + '\n')
    print(f'{len(hashes)} efeitos Ogg baixados em {ROOT}')
