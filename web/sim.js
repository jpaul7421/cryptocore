// JavaScript port of the CryptoCore-32 assembler and CPU (src/cryptocore.hpp) for the web demo.
const OPS = {ADD:'R',SUB:'R',XOR:'R',AND:'R',OR:'R',ROL:'I',ADDI:'I',ORI:'I',LUI:'U',LW:'M',SW:'M',
             BEQ:'B',BNE:'B',JMP:'J',QR:'Q',SIG:'I',HALT:'N'};
function assemble(src) {
  const lines = [], labels = {};
  for (let l of src.split('\n')) {
    l = l.split('#')[0].trim();
    let c;
    while ((c = l.indexOf(':')) >= 0) { labels[l.slice(0, c).trim()] = lines.length; l = l.slice(c + 1).trim(); }
    if (l) lines.push(l);
  }
  const reg = s => Number(s.slice(1));
  return lines.map(l => {
    const [op, ...a] = l.split(/[\s,]+/), f = OPS[op];
    if (f === 'R') return [op, reg(a[0]), reg(a[1]), reg(a[2])];
    if (f === 'I') return [op, reg(a[0]), reg(a[1]), Number(a[2])];
    if (f === 'U') return [op, reg(a[0]), Number(a[1])];
    if (f === 'M') { const m = a[1].match(/^(-?\w+)\((r\d+)\)$/); return [op, reg(a[0]), reg(m[2]), Number(m[1])]; }
    if (f === 'B') return [op, reg(a[0]), reg(a[1]), labels[a[2]]];
    if (f === 'J') return [op, labels[a[0]]];
    if (f === 'Q') return [op, ...a.map(reg)];
    return [op];
  });
}
const rol = (x, n) => (n &= 31) ? ((x << n) | (x >>> (32 - n))) >>> 0 : x >>> 0;
const sigma = (x, n) => {
  const rr = k => rol(x, 32 - k);
  return ([rr(2)^rr(13)^rr(22), rr(6)^rr(11)^rr(25), rr(7)^rr(18)^(x>>>3), rr(17)^rr(19)^(x>>>10)][n]) >>> 0;
};
function run(prog, mem) {
  const r = new Uint32Array(32);
  let pc = 0, instrs = 0, qr = 0, sig = 0;
  while (instrs < 1e7) {
    const [op, a, b, c, d] = prog[pc++];
    instrs++;
    switch (op) {
      case 'ADD': r[a] = r[b] + r[c]; break;
      case 'SUB': r[a] = r[b] - r[c]; break;
      case 'XOR': r[a] = r[b] ^ r[c]; break;
      case 'AND': r[a] = r[b] & r[c]; break;
      case 'OR':  r[a] = r[b] | r[c]; break;
      case 'ROL': r[a] = rol(r[b], c); break;
      case 'ADDI': r[a] = r[b] + c; break;
      case 'ORI': r[a] = r[b] | c; break;
      case 'LUI': r[a] = b << 16; break;
      case 'LW': r[a] = mem[r[b] + c]; break;
      case 'SW': mem[r[b] + c] = r[a]; break;
      case 'BEQ': if (r[a] === r[b]) pc = c; break;
      case 'BNE': if (r[a] !== r[b]) pc = c; break;
      case 'JMP': pc = a; break;
      case 'SIG': r[a] = sigma(r[b], c); sig++; break;
      case 'QR':
        r[a] += r[b]; r[d] = rol(r[d] ^ r[a], 16); r[c] += r[d]; r[b] = rol(r[b] ^ r[c], 12);
        r[a] += r[b]; r[d] = rol(r[d] ^ r[a], 8);  r[c] += r[d]; r[b] = rol(r[b] ^ r[c], 7);
        qr++; break;
      case 'HALT': return {instrs, qr, sig};
    }
    r[0] = 0;
  }
  throw new Error('step limit hit');
}
// Same key, nonce and counter as RFC 7539 section 2.4.2.
function chacha(asm, data) {
  const mem = new Uint32Array(2112), key = [...Array(32).keys()], nonce = [0,0,0,0,0,0,0,0x4a,0,0,0,0];
  mem.set([0x61707865, 0x3320646e, 0x79622d32, 0x6b206574]);
  const put = (at, bytes) => bytes.forEach((v, i) => mem[at + (i >> 2)] |= v << (8 * (i % 4)));
  put(4, key); put(13, nonce); put(64, [...data]);
  mem[12] = 1; mem[16] = Math.ceil(data.length / 64);
  const stats = run(assemble(asm), mem);
  const out = Uint8Array.from(data, (_, i) => mem[1088 + (i >> 2)] >>> (8 * (i % 4)));
  return {out, ...stats};
}
const primes = [];
for (let n = 2; primes.length < 64; n++) if (primes.every(p => n % p)) primes.push(n);
const frac = x => Math.floor((x - Math.floor(x)) * 4294967296);
function sha256(asm, data) {
  const m = [...data, 0x80];
  while (m.length % 64 !== 56) m.push(0);
  const bits = BigInt(data.length) * 8n;
  for (let i = 7n; i >= 0n; i--) m.push(Number((bits >> (8n * i)) & 255n));
  const mem = new Uint32Array(2112);
  primes.forEach((p, i) => mem[64 + i] = frac(Math.cbrt(p)));
  primes.slice(0, 8).forEach((p, i) => mem[128 + i] = frac(Math.sqrt(p)));
  mem[136] = m.length / 64;
  m.forEach((v, i) => mem[200 + (i >> 2)] |= v << (24 - 8 * (i % 4)));
  const stats = run(assemble(asm), mem);
  return {hex: [...mem.slice(128, 136)].map(w => w.toString(16).padStart(8, '0')).join(''), ...stats};
}
