"""New, explicitly populated inputs. No stored fixture is patched on disk.

The installed source material stays in memory. The receipt contains only
identifiers, extents and digests. This provider runs independently on each
side; it is NOT an emulator of the callees or a source of map decisions.
"""
from copy import deepcopy
from hashlib import sha256
import json
from pathlib import Path

import check_dos16_handlers as h
from fixture_strings import Buffer, Unproved, inputs
from semantic_cases import ptr

LOAD, ASSIGN, APPEND, FORMAT = 0x0af80b0b, 0x0af80b25, 0x0af80b98, 0x0af81366
COMPARE, PROMPT = 0x0af80c10, 0x03c5002a
PRODUCERS = (LOAD, ASSIGN, APPEND, FORMAT)
# Each [start, next) is a complete Pascal object. No instruction bytes.
CS = {
    '0818': (0x7f4, 0x818),
    '0989': (0x97a, 0x97b, 0x984, 0x989),
    '0D6D': (0xd4c, 0xd51, 0xd57, 0xd5e, 0xd64, 0xd6d),
    '10C7': (0x109d, 0x10a1, 0x10a6, 0x10c7),
}
# Two DS choice operands from U0068:0989. DS paragraph checked at SYSTEM init.
CHOICES = ((0x4b6, 0x4d8), (0x4df, 0x4fc))
MEDIA = {
    'START.EXE': 'd825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd',
    'GAME.OVR': '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614',
}


def require(ok, *reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def seal(obj):
    return digest(json.dumps(obj, sort_keys=True, separators=(',', ':')).encode())


def installed(listing, row):
    name = row['id'][-4:]
    unit = int(row['id'].split('_')[1], 16)
    offsets = CS[name]
    require(offsets[-1] == row['start'], 'body boundary')
    source = {}

    def take(kind, start, stop, image, base, fixups):
        first, end = start + base, stop + base
        require(0 <= first < end <= len(image), 'missing installed source')
        require(not set(range(first-1, end)).intersection(fixups), 'relocated source')
        data = bytes(image[first:end])
        require(data[0] + 1 == len(data), 'unproved Pascal span', kind, start)
        source[kind, start] = data

    for start, stop in zip(offsets, offsets[1:]):
        take('code', start, stop, listing.code[unit], 0, listing.fix[unit])
    if name == '0989':
        init = [listing.insn(('R', 0xaf8, ip)) for ip in (0xed, 0xf0)]
        require([(i.mnemonic, i.op_str) for i in init] ==
                [('mov', 'dx, 0xc7c'), ('mov', 'ds, dx')], 'data segment binding')
        for start, stop in CHOICES:
            take('data', start, stop, listing.im, 0xc7c0, listing.reloc)
    return source


def repack(row, parent, span, sources, occupied):
    """Construct a new input, not an edit to a recorded response."""
    ds, ss, sp = h.LAYOUTS[parent['layout']]
    require(span[0] <= ptr(ss, sp-2) < span[1], 'missing measured owner')
    forbidden = [span, (ptr(h.CODE_SEG, row['start']), ptr(h.CODE_SEG, row['end'])), *occupied]
    for _, address, data in parent['pokes']:
        forbidden.append((address, address + len(bytes.fromhex(data))))
    case = deepcopy(parent)
    for (kind, offset), data in sources.items():
        start = (h.CODE_SEG if kind == 'code' else ds)*16 + offset
        end = start + len(data)
        require(offset + len(data) <= 65536 and end <= h.RAM_SIZE, 'source wrap')
        require(not any(start < hi and lo < end for lo, hi in forbidden),
                'source overlap', kind, offset)
        forbidden.append((start, end))
        case['pokes'].append([0, start, data.hex()])
    return case


def produced(tag, args, values):
    """Destination, complete result, and actual writes relative to that object.

    The length cap in 1366 is part of the operation (138E/1394/13A8),
    not permission to truncate a provider result to fit an unknown owner.
    """
    if tag == LOAD:
        dst, data = args[0], values[1]
    elif tag == ASSIGN:
        dst, data = args[1], values[0]
        require(data[0] <= args[2] == 40, 'unexpected assignment width')
    elif tag == FORMAT:
        high, low, width, dst, limit = args
        require(high == width == 0 and 0 <= low <= 255 and limit == 1, 'format domain')
        data = bytes((1, str(low).encode('ascii')[0]))
    elif tag == APPEND:
        dst = args[0]
        old, extra = values
        require(len(old) == old[0]+1 and len(extra) == extra[0]+1, 'partial append input')
        require(old[0]+extra[0] <= 255, 'outside bounded append')
        data = bytes((old[0]+extra[0],)) + old[1:] + extra[1:]
    else:
        return None
    require(dst.name[0] == 'local' and data[0]+1 == len(data), 'invalid output')
    if len(data) > dst.size:
        raise Unproved(('output extent', dst.name, len(data), dst.size))
    writes = [(0, data)] if tag != APPEND else [(0, data[:1]), (len(old), extra[1:])]
    return dst.name[1], data, writes


def service(tag, args, caps, stopped):
    values = inputs(tag, args, caps)
    parts = []
    for buf, val in zip(args, values, strict=True):
        if isinstance(buf, Buffer):
            role, off = buf.name
            # Named by-value local objects include their proven extent.
            # External input identity is content, not a segmented address.
            role = [role, off, buf.size] if role == 'local' else 'external'
            parts.append([role, len(val), digest(val)] if isinstance(val, bytes) else [role, 'out'])
        elif isinstance(val, bytes):
            parts.append(['borrow', len(val), digest(val)])
        else:
            parts.append(val)
    write = None if stopped else produced(tag, args, values)
    return parts, write


def observe_write(write, read):
    if write is None:
        return None
    dst, data, writes = write
    effects = []
    for at, chunk in writes:
        actual = read(dst, at, len(chunk))
        require(actual == chunk, 'incorrect service write', dst, at)
        effects.append([at, len(actual), digest(actual)])
    result = read(dst, 0, len(data))
    require(result == data, 'changed output content', dst)
    return [dst, len(data), digest(result), effects]


def state(memory, span):
    """Hash all non-frame RAM, with the exact interval included in the binding."""
    lo, hi = span
    require(0 <= lo < hi <= len(memory) == h.RAM_SIZE, 'memory span')
    hsh = sha256()
    hsh.update(memoryview(memory)[:lo])
    hsh.update(memoryview(memory)[hi:])
    return hsh.hexdigest()


def observed_pokes(case, ordinal, read):
    ranges = []
    for n, address, hexdata in case['pokes']:
        if n == ordinal:
            count = len(bytes.fromhex(hexdata))
            ranges.append([address, count, digest(bytes(read(address+i) for i in range(count)))])
    return ranges


def visible(name, tag, read):
    if tag == 0x08020716:
        return [read(d) for d in (2, 1, 6, 5, 4, 3)]
    if tag != PROMPT:
        return []
    key, decision, ext = (3, 2, 4) if name == '0989' else (44, 1, 2)
    return [read(k) for k in (key, decision, ext)]


def check_equal(actual, wanted, key, ordinal):
    require(actual.keys() == wanted.keys(), key, ordinal, 'missing observation')
    for field in wanted:
        require(actual[field] == wanted[field], key, ordinal, field, 'semantic mismatch')
