"""Exercise the RecompLauncher choices with the game CLI parser, without an ISO."""
import json
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
profile = json.loads((root / 'recomplauncher.json').read_text())
# Redump PSP record 30582, USA v1.00. See docs/RELEASE.md.
disc = next(i for i in profile['inputs'] if i['id'] == 'game')
assert [(d['size'], d['crc32']) for d in disc['dumps']] == [(878641152, 'fb3ba4ca')]
settings = {s['id']: s for s in profile['settings']}
assert {'window', 'display', 'filter', 'smoothing', 'audio', 'logos'} <= settings.keys()

with tempfile.TemporaryDirectory() as tmp:
    probe = Path(tmp) / 'parse'
    subprocess.run(['c++', '-std=c++20', '-I', str(root / 'game/platform/linux'),
                    '-x', 'c++', '-', '-o', str(probe)], check=True, text=True, input='''
#include "launch_options.hpp"
#include <iostream>
int main(int argc, char **argv) {
    auto opts = rengoku_cli::parse(argc, argv);
    std::cout << opts.mute << " " << opts.settings.at("RGL_FULLSCREEN").has_value()
              << " " << opts.settings.at("CGS_SKIP_LOGOS").has_value();
}
''')
    def parse(args):
        return subprocess.check_output([str(probe), *args], text=True)

    for item in settings.values():
        assert item['in'] == 'args'
        for choice in item['choices']:
            parse(choice['args'])
    def preset(index):
        return [arg for s in settings.values() for arg in s['choices'][index]['args']]
    assert parse(preset(-1)) == '1 1 1'
    assert parse(preset(0)) == '0 0 0'
print('ISO record and launcher argument choices passed')
