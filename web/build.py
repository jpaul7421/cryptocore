# Builds web/index.html from page.html, sim.js and the programs in asm/.
import json, pathlib
w = pathlib.Path(__file__).parent
asm = {n: (w.parent / 'asm' / f'{n}.asm').read_text() for n in ('chacha_sw', 'chacha_qr', 'sha256_sw', 'sha256_sig')}
page = (w / 'page.html').read_text()
page = page.replace('/*SIM*/', (w / 'sim.js').read_text()).replace('/*ASM*/', 'const ASM = ' + json.dumps(asm) + ';')
(w / 'index.html').write_text(page)
