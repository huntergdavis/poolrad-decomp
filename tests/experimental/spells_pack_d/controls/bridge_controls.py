"""Host boundary controls; no imports of the original runner or media."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from d_bridge import Bridge, Ref, Refused, Request, ROLES, Scalar
from d_services import args


def refuse(fn, expected):
    try:
        fn()
    except Refused as exc:
        if expected not in str(exc):
            raise RuntimeError('wrong refusal') from exc
    else:
        raise RuntimeError('negative control passed unexpectedly: ' + expected)


def check(condition, name):
    if not condition:
        raise RuntimeError(name)


class Probe(Bridge):
    def __init__(self):
        self.generation = 0
        self.leases = {}
        self.null_roles = {}
        self.cells = {}

    def fetch(self, seg, off, width):
        check(width == 4, 'reference source width')
        return self.cells[seg, off]


b = Probe()
member = b.mint(0x10002000, 'MEMBER')
item = b.mint(0x10002000, 'RECORD')
check(b.physical(member, 'MEMBER') == b.physical(item, 'RECORD'), 'control must use equal physical values')
refuse(lambda: b.physical(item, 'MEMBER'), 'wrong reference role')
refuse(lambda: b.physical(Ref(item.token, ROLES.index('MEMBER')), 'MEMBER'), 'wrong-role')
nil = b.mint(0, 'MEMBER')
zero_record = b.mint(0, 'MEMBER', zero_view=True)
refuse(lambda: b.physical(nil, 'MEMBER'), 'nil dereference')
refuse(lambda: b.physical(nil, 'RECORD', allow_nil=True), 'wrong reference role')
check(b.physical(nil, 'MEMBER', allow_nil=True) == b.physical(zero_record, 'MEMBER') == 0 and
      not nil.token and zero_record.token, 'nullable and legacy zero-address bindings are distinct')
b.generation += 1
refuse(lambda: b.physical(member, 'MEMBER'), 'stale reference')
b.cells[2, 4] = 0x10002000
bound = b.mint(0x10002000, 'MEMBER', (2, 4))
check(b.physical(bound, 'MEMBER') == 0x10002000, 'bound positive control')
b.cells[2, 4] += 1
refuse(lambda: b.physical(bound, 'MEMBER'), 'rebound reference')
args(b, Request(first=Scalar(0, 1)), first=255)
refuse(lambda: args(b, Request(first=Scalar(0, 0)), first=255), 'required service scalar')
refuse(lambda: args(b, Request(first=Scalar(0, 2)), first=255), 'required service scalar')
refuse(lambda: args(b, Request(first=Scalar(256, 1)), first=255), 'required service scalar')
refuse(lambda: args(b, Request(first=Scalar(0, 1))), 'undeclared service scalar')
print('Pack D: bridge accepted zero controls and rejected 10 invalid bindings')
