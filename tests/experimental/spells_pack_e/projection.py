"""Adapter-only grants: region, offset, width, access, owner roles, result role."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Grant:
    space: str
    offset: int
    width: int
    mode: str
    owners: tuple
    kind: str
    count: int
    stride: int
    signed_index: bool


def part(space, off, width=1, mode='r', roles='', kind='SCALAR', count=1, stride=1, signed=False):
    return Grant(space, off, width, mode, tuple(roles.split()), kind, count, stride, signed)


def ds(off, **kw): return part('ds', off, **kw)
def loc(off, **kw): return part('local', off, **kw)
def arg(off, **kw): return part('argument', off, **kw)
def obj(off, roles, **kw): return part('object', off, roles=roles, **kw)


def pointer(field, off, kind='MEMBER', **kw):
    return field(off, width=4, kind=kind, **kw)


def table(off, **kw):
    return ds(off, stride=16, count=256, **kw)


# Allocation, caller cleanup bytes, declared result bytes.
FRAMES = {
    '9E_0FD2': (4,4,0), '86_1A8A': (14,0,0), '38_2915': (2,2,0),
    '86_190F': (16,0,0), '86_136E': (18,0,0), '86_30A2': (12,0,0),
    '86_059C': (2,2,1), '86_10A7': (2,0,0), '7D_0BB2': (8,4,0),
    '86_185B': (20,0,0), '86_2540': (26,0,0), '86_1822': (12,0,0),
    '86_0A91': (24,8,0), '9E_0E2E': (2,4,1), '5E_20C3': (34,8,0),
    '86_1439': (2,0,0), '86_0F4F': (44,6,0), '86_3413': (0,0,0),
    '86_0729': (2,2,1), '38_1545': (12,6,0), '86_1A4F': (12,0,0)
}

# Only unconditional address operands may represent physical zero as an
# actual view. List terminators and tested optionals retain their nil value.
ZERO_VIEWS = {
    '86_190F': ('CURRENT',), '86_059C': ('CURRENT',), '7D_0BB2': ('COUNTER',),
    '86_185B': ('POISON_TARGET',), '86_2540': ('TARGET',),
    '86_0A91': ('OUT','TARGETS'), '86_0F4F': ('TARGETS',),
    '38_1545': ('CALL_MEMBER','OWNER_LINK'), '5E_20C3': ('OUT','CURRENT','OWNER_LINK')
}
spell = ds(0x681b)
active = pointer(ds, 0x5d92)
head = pointer(ds, 0x5d96)
next_member = pointer(obj, 0x104, roles='MEMBER')
target = pointer(ds, 0x6c95)
level = obj(0x11b, 'MEMBER')
result = loc(-1, mode='rw')
count = ds(0x6c94, mode='rw')
targets = pointer(ds, 0x6c91, count=257, stride=4, mode='rw')
owner_link = pointer(obj, 0x108, 'LINK', roles='MEMBER')
link_target = pointer(obj, 0xa, roles='LINK')
out_flag = dict(OUT=pointer(arg, 6, 'FLAG'), OUT_VALUE=obj(0, 'FLAG', mode='w'))
mode = table(0x3200)
ready = ds(0x6820, mode='w')
FIELDS = {
    '9E_0FD2': dict(CALL_MEMBER=pointer(arg, 6), MATCHED_NODE=pointer(loc, -4, 'NODE')),
    '38_2915': dict(SPELL=spell, ADJUSTMENT=result, BASE=arg(6), THRESHOLD=loc(-2, mode='rw'),
                    PENDING=ds(0x6817), DAMAGE_FLAGS=ds(0x6819)),
    '86_190F': dict(SPELL=spell, CURRENT=active, LEVEL=level, HEAD=head, TYPE=obj(0x9f,'MEMBER'),
                    NEXT=next_member, CURSOR=pointer(loc,-4,mode='rw'), TARGET_COUNT=count,
                    TARGETS=pointer(ds,0x6c91,mode='w',count=256,stride=4), BUDGET=ds(0x4844,mode='rw')),
    '86_136E': dict(TARGET=target, TARGET_COUNT=ds(0x6c94)),
    '86_059C': dict(CURRENT=active, RESULT=result, INDEX=loc(-2, mode='rw'), CHOICE_MODE=arg(6),
                    CHOICE_HEAD=pointer(ds,0x4766,'LIST',mode='rw'), CHOICE_BYTES=ds(0x476a,count=21,mode='w'),
                    PREPARED=obj(0x17,'MEMBER',count=256), KNOWN=obj(0x32,'MEMBER',count=256),
                    GROUP=table(0x31fa), SUBGROUP=table(0x31fb),
                    PERMISSION=obj(0xb1-512,'MEMBER',count=1021)),
    '7D_0BB2': dict(COUNTER=pointer(arg,6,'FLAG'), COUNTER_VALUE=obj(0,'FLAG',mode='rw'), HEAD=head,
                    CURSOR=pointer(loc,-6,mode='rw'), TICK=obj(0x2c,'MEMBER',mode='rw'), NEXT=next_member,
                    INDEX=result, VALUE=loc(-2,mode='rw'), TIMER_FLAG=loc(-7,mode='w'),
                    DELAY=ds(0x6dcf,count=256,mode='w')),
    '86_185B': dict(SPELL=spell, TARGET=pointer(ds,0x6c95,mode='rw'), POISON_TARGET=pointer(loc,-8,mode='rw'),
                    BUSY=obj(0x10c,'MEMBER'), LEVEL=obj(0x11b,'MEMBER',mode='rw')),
    '86_2540': dict(TARGET=target, ITEM_HEAD=pointer(obj,0xc8,'ITEM',roles='MEMBER'),
                    ITEM_CURSOR=pointer(loc,-4,'ITEM',mode='rw'), CURSED=obj(0x36,'ITEM',mode='rw'),
                    FOUND=loc(-5,mode='rw'), ITEM_NEXT=pointer(obj,0x2a,'ITEM',roles='ITEM')),
    '86_0A91': dict(**out_flag, HEAD=head, CURRENT=active, NEXT=next_member, ROW=arg(12),
                    TARGETS=targets, TARGET_COUNT=count, TARGET_REF=pointer(ds,0x6db5,mode='rw'),
                    SELECTOR=table(0x3201)),
    '9E_0E2E': dict(COUNT_ARG=arg(8), RANGE_ARG=arg(6), DICE_COUNT=ds(0x681c,mode='w'), RESULT=result),
    '5E_20C3': dict(**out_flag, CURRENT=active, OWNER_LINK=owner_link, LINK_TARGET=link_target,
                    TARGET_COUNT=ds(0x6c94,mode='w'), READY=ready, ROW=arg(12), INPUT_FLAG=arg(10),
                    TARGET_MODE=mode, X=ds(0x6db9,mode='rw'), Y=ds(0x6dba,mode='rw'),
                    TARGETS=pointer(ds,0x6c91,count=256,stride=4,mode='rw'),
                    AREA_LIST=pointer(ds,0x6716,'LIST'), AREA_COUNT=ds(0x671a),
                    AREA_KEY=ds(0x6718,stride=3,count=256),
                    AREA_MEMBER=pointer(ds,0x65b9,stride=4,count=256),
                    CANDIDATE=pointer(loc,-10), LIMIT=loc(-12,mode='rw'), REMAINING=result,
                    COUNT=loc(-2,mode='rw'), SCAN=loc(-3,mode='rw'), FOUND=loc(-11,mode='rw')),
    '86_1439': dict(SPELL=spell, ADJUSTMENT=result),
    '86_0F4F': dict(SPELL=spell, TARGET_COUNT=ds(0x6c94), TARGETS=pointer(ds,0x6c91,count=256,stride=4,mode='rw'),
                    GAME_MODE=ds(0x49f3), TYPE=obj(0x10e,'MEMBER'), INDEX=loc(-42,mode='rw'),
                    COUNT=loc(-43,mode='rw'), CAPTION=pointer(arg,6,'TEXT'), WANTED=arg(10), READY=ready),
    '86_3413': dict(KEY_OVERRIDE=ds(0x6dbf,mode='w'), REDRAW=ds(0x6821,mode='w'),
                    REMOVAL=ds(0x681f,mode='w'), TARGET_REF=pointer(ds,0x6db5,mode='w')),
    '86_0729': dict(KEY_OVERRIDE=ds(0x6dbf), ROW=arg(6), RANGE_STEP=table(0x31fd),
                    RANGE_BASE=table(0x31fc), TARGET_MODE=mode, RESULT=result, COMPUTED=loc(-2,mode='rw')),
    '38_1545': dict(CALL_MEMBER=pointer(arg,8), OWNER_LINK=owner_link, LINK_TARGET=link_target,
                    SAVE_MODIFIER=arg(6), POISON_RECORD=pointer(ds,0x6826,mode='rw')),
}
for routine in ('86_1A8A','86_30A2','86_10A7','86_1822','86_1A4F'):
    FIELDS[routine] = dict(SPELL=spell)
