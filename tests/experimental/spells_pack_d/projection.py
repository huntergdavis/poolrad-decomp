"""Adapter-only exact frame and field grants for the frozen Pack D rows."""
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


FRAMES = {
    '38_0679': (2,10,0), '38_317A': (0,10,0), '38_2E08': (0,10,0), '38_11F9': (2,10,0),
    '38_2814': (4,10,0), '38_1E77': (20,10,0), '38_1355': (0,10,0), '6A_019C': (6,4,0),
    '86_17E9': (18,0,0), '1E_02ED': (0x118,0,0), '86_28BC': (8,12,0), '86_228A': (2,0,1),
    '6A_0000': (14,4,2), '86_263D': (12,0,0), '86_24D6': (12,0,0), '6A_0214': (4,0,0),
    '9E_110D': (0,12,0), '86_2C43': (26,0,0), '9E_0000': (0,12,0), '86_028D': (0x106,2,0),
    '38_001F': (2,10,1), '86_2385': (28,0,0), '38_2122': (0x136,6,0), '38_0000': (0,2,0),
    '86_1499': (12,0,0), '86_2BB7': (2,0,0), '86_232F': (2,0,0), '9E_100A': (2,4,0),
    '6A_0824': (4,0,0), '9E_175D': (6,8,1),
}

RECORD6=arg(6,width=4,kind='RECORD')
RECORD=arg(12,width=4,kind='RECORD')
ACTIVE=ds(0x5d92,width=4,kind='MEMBER')
SAVED_TARGET=ds(0x6826,width=4,mode='rw',kind='TARGET')
FIRST_TARGET=ds(0x6c95,width=4,kind='TARGET')
LINK=dict(CALL_RECORD=RECORD, LINK_FIELD=obj(0x108,'RECORD',width=4,kind='LINK'),
          LINK_TARGET=obj(0x0a,'LINK',width=4,kind='TARGET'), SAVED_TARGET=SAVED_TARGET)
CHECK=ds(0x6822,mode='rw')
SPELL=ds(0x681b)
BUSY=ds(0x681f,mode='w')
NODE_HEAD=obj(0xc8,'RECORD',width=4,kind='NODE')
NODE_NEXT=obj(0x2a,'NODE',width=4,kind='NODE')
RECORD_TAG=obj(0x17,'RECORD',count=256)
DESCRIPTOR=ds(0x31fb,count=256,stride=16)

FIELDS={
    '38_0679':dict(LINK,GATE_A=obj(0x9f,'TARGET'),GATE_B=obj(0x6c,'TARGET'),INDEX=loc(-1,mode='rw'),CHECK=CHECK),
    '38_317A':dict(CALL_RECORD=RECORD,CALL_FLAG=arg(6)),
    '38_2E08':dict(SAVE_CATEGORY=ds(0x682a),SAVE_ROLL=ds(0x6816,mode='w')),
    '38_11F9':dict(LINK,ACTIVE=ACTIVE,GATE_A=obj(0x9f,'MEMBER'),GATE_B=obj(0x6c,'MEMBER'),INDEX=loc(-1,mode='rw'),CHECK=CHECK),
    '38_2814':dict(CALL_RECORD=RECORD),
    '38_1E77':dict(LINK,LOCAL_X=loc(-7,mode='w'),LOCAL_Y=loc(-8,mode='w'), SPELL=ds(0x681b,mode='w'),
                   LEVEL=obj(0x10e,'RECORD'),EFFECT_CURSOR=loc(-6,width=4,kind='NODE')),
    '38_1355':{},
    '6A_019C':dict(CALL_RECORD=RECORD6,INDEX=loc(-1,mode='rw'),NODE_HEAD=NODE_HEAD,NODE_NEXT=NODE_NEXT,
                   NODE_CURSOR=loc(-5,width=4,mode='rw',kind='NODE'),NODE_TAG=obj(0x3b,'NODE',mode='rw',count=256)),
    '86_17E9':dict(SPELL=SPELL),
    '1E_02ED':dict(ACTIVE=ACTIVE,MARK=loc(-0x107,mode='rw'),AUXILIARY=loc(-0x104,mode='w'),ANSWER=loc(-0x105,mode='rw'),
                   INDEX=loc(-0x106,mode='rw'),KEY_TABLE=ds(0x113,count=256),BUSY=BUSY),
    '86_28BC':dict(CALL_FLAG=arg(6,width=4,kind='FLAG'),FLAG_VALUE=obj(0,'FLAG',mode='w'),CALL_X=arg(16),CALL_Y=arg(14),
                   CELL_A=loc(-5),CELL_B=loc(-6),CELL_GATE=ds(0x2744,count=256,stride=4),
                   MEMBER_TABLE=ds(0x65b9,width=4,kind='TARGET',count=256,stride=4),SAVED_TARGET=loc(-4,width=4,mode='rw',kind='TARGET'),
                   DAMAGE_FLAGS=ds(0x6819,mode='w'),CALL_AMOUNT=arg(12),CALL_SECOND=arg(10)),
    '86_228A':dict(MARK=loc(-1,mode='rw'),FIRST_TARGET=FIRST_TARGET,BUSY=BUSY),
    '6A_0000':dict(CALL_RECORD=RECORD6,INDEX=loc(-11,mode='rw'),NODE_HEAD=NODE_HEAD,NODE_NEXT=NODE_NEXT,
                   NODE_CURSOR=loc(-10,width=4,mode='rw',kind='NODE'),NODE_TAG=obj(0x3b,'NODE',count=256),RECORD_TAG=RECORD_TAG,
                   DESCRIPTOR=DESCRIPTOR,RECORD_MAX=loc(-3,mode='rw'),NODE_MAX=loc(-4,mode='rw'),RECORD_SUM=loc(-5,mode='rw'),
                   NODE_SUM=loc(-6,mode='rw'),LOOKUP=loc(-12,mode='rw'),TIER=loc(-13,mode='rw'),
                   RECORD_TIER=obj(0x2c,'RECORD',mode='w'),WEIGHT=loc(-2,width=2,mode='rw')),
    '86_263D':dict(SPELL=SPELL),
    '86_24D6':dict(SPELL=SPELL,ACTIVE=ACTIVE,LEVEL=obj(0x10e,'MEMBER')),
    '6A_0214':dict(PARTY_HEAD=ds(0x5d96,width=4,kind='MEMBER'),PARTY_NEXT=obj(0x104,'MEMBER',width=4,kind='MEMBER'),
                   MEMBER_CURSOR=loc(-4,width=4,kind='MEMBER',mode='rw')),
    '9E_110D':dict(CALL_FLAG=arg(6,width=4,kind='OUT_A'),CALL_OTHER=arg(10,width=4,kind='OUT_B'),
                   CALL_RECORD=arg(14,width=4,kind='RECORD'),TAG_SOURCE=obj(3,'RECORD'),
                   OUTPUT_A=obj(0,'OUT_A',mode='w'),OUTPUT_B=obj(0,'OUT_B',mode='rw')),
    '86_2C43':dict(FIRST_TARGET=FIRST_TARGET,SAVED_TARGET=loc(-4,width=4,kind='TARGET',mode='rw'),
                   RESTORE_COUNT=obj(0x74,'TARGET',mode='rw'),RESTORE_POINTS=obj(0x75,'TARGET',mode='rw'),
                   HP_CAP=obj(0x32,'TARGET',mode='rw'),HP_CURRENT=obj(0x11b,'TARGET',mode='rw'),HP_RESERVE=obj(0xb1,'TARGET',mode='rw'),
                   RESTORE_QUOTIENT=loc(-5,mode='rw'),RESTORE_MAX=loc(-6,mode='rw'),RESTORE_LEVEL=loc(-7,mode='rw'),
                   RESTORE_STEP=loc(-12,mode='rw'),INDEX=loc(-13,mode='rw'),
                   RESTORE_SLOT=obj(0x96,'TARGET',count=256,signed=True,mode='rw'),
                   BEST_LOW=loc(-11,width=2,mode='rw'),BEST_HIGH=loc(-9,width=2,mode='rw'),
                   TABLE_LOW=part('restoration_table',0x409b,width=2,count=65536),
                   TABLE_HIGH=part('restoration_table',0x409d,width=2,count=65536),
                   RECORD_POINTS_LOW=obj(0xac,'TARGET',width=2,mode='rw'),RECORD_POINTS_HIGH=obj(0xae,'TARGET',width=2,mode='rw')),
    '9E_0000':dict(WORD_A=arg(14,width=2),WORD_B=arg(12,width=2),WORD_C=arg(10,width=2),WORD_D=arg(8,width=2),
                   CALL_KEY=arg(6),SELECTOR=arg(16)),
    '86_028D':dict(NODE_HEAD=ds(0x4766,width=4,kind='NODE',mode='rw'),NODE_CURSOR=loc(-4,width=4,kind='NODE',mode='rw'),
                   NODE_NEXT=obj(0x2a,'NODE',width=4,kind='NODE',mode='rw'),NODE_HEADING=obj(0x29,'NODE',mode='rw'),
                   CHOICE_GROUP=loc(-5,mode='rw'),CHOICE_STATE=loc(-6,mode='rw'),CHOICE_CODE=arg(6),DESCRIPTOR=DESCRIPTOR,
                   CHOICE_HISTORY=ds(0x476a,count=256,signed=True,mode='w'),CHOICE_PREVIOUS_ITEM=ds(0x4769,count=256,signed=True)),
    '38_001F':dict(BUSY=ds(0x681f),CALL_RECORD=RECORD,CALL_KEY=arg(10),CALL_AMOUNT=arg(6,width=2),CALL_SECOND=arg(8),MARK=loc(-1,mode='rw')),
    '86_2385':dict(BUSY=ds(0x6820,mode='w'),SPELL=SPELL,LEVEL=loc(-2,mode='rw'),RESTORE_COUNT=ds(0x6c94),
                   RESTORE_MAX=loc(-16,mode='rw'),INDEX=loc(-1,mode='rw'),MARK=loc(-7,mode='rw'),FIRST_TARGET=FIRST_TARGET,
                   SAVED_TARGET=loc(-6,width=4,mode='rw',kind='TARGET'),EFFECT_HEAD=obj(0x7f,'TARGET',width=4,kind='NODE'),
                   NODE_CURSOR=loc(-11,width=4,mode='rw',kind='NODE'),SAVED_NEXT=loc(-15,width=4,mode='rw',kind='NODE'),
                   DISPEL_CURSOR_TEST=loc(-11,width=4,kind='NODE'),DISPEL_REMOVAL_NODE=loc(-11,width=4,kind='NODE'),
                   EFFECT_NEXT=obj(5,'NODE',width=4,kind='NODE'),EFFECT_WORD=obj(3,'NODE'),EFFECT_KEY=obj(0,'NODE'),
                   RESTORE_LEVEL=ds(0x4845,mode='rw'),ROLL_GATE=ds(0x4844,mode='rw')),
    '38_2122':dict(CALL_AMOUNT=arg(6),CALL_RECORD=arg(8,width=4,kind='RECORD'),STATUS_BYTE=obj(0x10c,'RECORD'),
                   HP_CAP=obj(0x32,'RECORD',mode='rw'),HP_RESERVE=obj(0xb1,'RECORD',mode='rw'),HP_CURRENT=obj(0x11b,'RECORD',mode='rw'),
                   RESTORE_COUNT=obj(0x74,'RECORD',mode='rw'),RESTORE_POINTS=obj(0x75,'RECORD',mode='rw'),
                   RESTORE_SLOT=obj(0x96,'RECORD',count=256,signed=True,mode='rw'),LEVEL=obj(0x73,'RECORD',mode='rw'),
                   RECORD_POINTS_LOW=obj(0xac,'RECORD',width=2,mode='w'),RECORD_POINTS_HIGH=obj(0xae,'RECORD',width=2,mode='w'),
                   DRAIN_SAVED_LOW=loc(-0x31,width=2),DRAIN_SAVED_HIGH=loc(-0x2f,width=2),DRAIN_OUTER=loc(-0x33,mode='rw'),
                   DRAIN_LIMIT=loc(-0x37,mode='rw'),DRAIN_SUM=loc(-0x34,mode='rw'),SUBINDEX=loc(-0x32,mode='rw'),
                   DRAIN_QUOTIENT=loc(-0x35,mode='rw'),DRAIN_INNER=loc(-0x36,mode='rw'),DRAIN_INNER_LIMIT=loc(-0x38,mode='rw')),
    '38_0000':dict(CALL_KEY=arg(6),PENDING_DAMAGE=ds(0x6818,mode='w'),PENDING_KEY=ds(0x6817,mode='rw')),
    '86_1499':dict(SPELL=SPELL),
    '86_2BB7':dict(SPELL=SPELL,MARK=loc(-1,mode='rw'),GLOBAL_X=ds(0x6db9),GLOBAL_Y=ds(0x6dba)),
    '86_232F':dict(MARK=loc(-1,mode='w')),
    '9E_100A':dict(CALL_RECORD=RECORD6,KEY_TABLE=ds(0xc13,count=256),INDEX=loc(-1,mode='rw')),
    '6A_0824':dict(ACTIVE=ACTIVE,RECORD_TAG=obj(0x17,'MEMBER',mode='rw',count=256),INDEX=loc(-1,mode='rw'),
                   SUBINDEX=loc(-2,mode='rw'),SAVED_BYTE=loc(-3,mode='rw')),
    '9E_175D':dict(CALL_RECORD=arg(10,width=4,kind='MEMBER'),CALL_FLAG=arg(6),CALL_AMOUNT=arg(8),MARK=loc(-1,mode='rw'),
                   HEAL_CAP=obj(0x32,'MEMBER'),HEAL_VALUE=obj(0x11b,'MEMBER',mode='rw'),STATUS_BYTE=obj(0x10c,'MEMBER',mode='rw'),
                   STATUS_GUARD=obj(0x10d,'MEMBER'),GAME_MODE=ds(0x49f3)),
}

# Retained read-throughs distinguish the legacy address zero from typed nil.
# A zero-address view here still resolves against the original typed role, source and generation.
ZERO_VIEWS={
    '38_0679': {'CALL_RECORD','LINK_FIELD','SAVED_TARGET'},
    '38_11F9': {'CALL_RECORD','LINK_FIELD','ACTIVE'},
    '38_1E77': {'CALL_RECORD','LINK_FIELD'},
    '6A_019C': {'CALL_RECORD'}, '6A_0000': {'CALL_RECORD'},
    '86_24D6': {'ACTIVE'}, '86_28BC': {'CALL_FLAG'},
    '9E_110D': {'CALL_FLAG','CALL_OTHER','CALL_RECORD'},
    '86_2C43': {'SAVED_TARGET'}, '86_028D': {'NODE_CURSOR'}, '86_2385': {'SAVED_TARGET','DISPEL_REMOVAL_NODE'},
    '38_2122': {'CALL_RECORD'}, '6A_0824': {'ACTIVE'}, '9E_175D': {'CALL_RECORD'},
}
