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


DAMAGE = ds(0x6818, mode='rw')
FLAGS = ds(0x6819)
MEMBER = ds(0x5d92, width=4, kind='MEMBER')
SELECTED = loc(-4, mode='rw', width=4, kind='TARGET')
RECORD = arg(12, width=4, kind='RECORD')
ACTOR = arg(12, width=4, kind='ACTOR')
ITEM = arg(8, width=4, kind='ITEM')
SPELL_ID = ds(0x681b)
FIRST_TARGET = ds(0x6c95, width=4, kind='TARGET')
LINK_FIELDS = dict(LIVE_MEMBER=MEMBER, MEMBER_LINK=obj(0xcc, 'MEMBER', width=4, kind='LINK'),
                   SAVED_LINK=loc(-4, mode='rw', width=4, kind='LINK'), LINK_CODE=obj(0x2e, 'LINK'),
                   DAMAGE=DAMAGE)

# frame bytes, argument bytes popped, width of the explicit scalar return (0 = procedure)
FRAMES = {
    '38_2B7D': (4, 10, 0), '38_10DE': (16, 10, 0), '38_1685': (0, 10, 0), '38_29F0': (0, 10, 0),
    '38_170B': (0, 10, 0), '38_0647': (0, 10, 0), '38_30A5': (6, 10, 0), '38_2D38': (4, 10, 0),
    '38_135C': (0, 10, 0), '38_2B20': (4, 10, 0), '38_2A87': (4, 10, 0), '38_1730': (0, 10, 0),
    '5E_3A86': (2, 10, 0), '38_2556': (14, 10, 0), '86_225D': (10, 0, 0), 'BA_0B73': (6, 4, 1),
    '86_106B': (0, 0, 0), '86_234C': (12, 0, 0), 'BA_2F57': (6, 6, 1), '86_328A': (4, 10, 0),
    '86_19C3': (2, 0, 0), '6A_0159': (2, 4, 0), '86_2217': (8, 0, 0),
}
FIELDS = {
    '38_2B7D': dict(LIVE_MEMBER=MEMBER, SELECTED=SELECTED, TARGET_BLOCK=obj(0x32, 'TARGET'),
                    MEMBER_FIRST=obj(0x2e, 'MEMBER'), MEMBER_SECOND=obj(0x73, 'MEMBER'), DAMAGE=DAMAGE),
    '38_10DE': dict(CALL_RECORD=RECORD, CALL_ITEM=ITEM, ITEM_KEY=obj(3, 'ITEM'),
                    COUNT=obj(0x10, 'RECORD', mode='rw')),
    '38_1685': dict(CALL_RECORD=RECORD), '38_170B': dict(CALL_RECORD=RECORD),
    '38_29F0': dict(SAVE_CATEGORY=ds(0x682a), SAVE_ROLL=ds(0x6816, mode='w')),
    '38_0647': {}, '38_135C': {},
    '38_30A5': dict(MODE=arg(6), CALL_ITEM=ITEM, CALL_ACTOR=ACTOR,
                    SAVED_ITEM=loc(-4, width=4, mode='rw', kind='ITEM'),
                    ITEM_MARK=obj(0x34, 'ITEM', mode='w'), ITEM_CODES=obj(0x3d, 'ITEM'),
                    ACTOR_CODE=obj(0xa0, 'ACTOR'), SAVED_NIBBLE=loc(-5, mode='rw'),
                    DAMAGE_FLAGS=ds(0x6819, mode='w'), GAME_MODE=ds(0x49f3), REDRAW=ds(0x6821, mode='w')),
    '38_2D38': dict(LINK_FIELDS, DAMAGE_FLAGS=FLAGS, DICE_COUNT=ds(0x681c)),
    '38_2B20': LINK_FIELDS,
    '38_2A87': dict(LIVE_MEMBER=MEMBER, SELECTED=SELECTED, TARGET_CODE=obj(0x2e, 'TARGET'),
                    HALVE_FLAG=ds(0x5589, count=256, stride=16), DAMAGE=DAMAGE),
    '38_1730': dict(CALL_RECORD=RECORD),
    '5E_3A86': dict(MODE=arg(6), CALL_ITEM=arg(8, width=4, kind='SLOT'), CALL_ACTOR=ACTOR,
                    ITEM_KEY=obj(3, 'SLOT'), SLOT_BY_KEY=ds(0x65b9, width=4, kind='SLOT_MEMBER', count=256, stride=4),
                    ACTIVE_SLOT_MEMBER=ds(0x6826, width=4, mode='rw', kind='SLOT_MEMBER'),
                    READY=obj(0x10d, 'ACTOR SLOT_MEMBER'), SLOT_MARK=obj(4, 'SLOT', mode='w'),
                    STAGE_A=obj(0x113, 'ACTOR', mode='w'), STAGE_B=obj(0x114, 'ACTOR', mode='w'),
                    STAGE_C=obj(0x115, 'ACTOR', mode='w'), STAGE_D=obj(0x117, 'ACTOR', mode='w'),
                    PROBE_RESULT=loc(-1, mode='w')),
    '38_2556': dict(SPELL_ID=SPELL_ID, DAMAGE_FLAGS=FLAGS),
    '86_225D': dict(SPELL_ID=SPELL_ID), '86_234C': dict(SPELL_ID=SPELL_ID),
    '86_19C3': dict(SPELL_ID=SPELL_ID, FIRST_TARGET=FIRST_TARGET),
    '86_106B': dict(TARGET_COUNT=ds(0x6c94), FIRST_TARGET=FIRST_TARGET),
    '86_2217': dict(FIRST_TARGET=FIRST_TARGET),
    'BA_0B73': dict(CALL_RECORD=arg(6, width=4, kind='RECORD'), ANY_MATCH=loc(-1, mode='rw'),
                    LOOKUP_INDEX=loc(-2, mode='rw'), LOOKUP_KEY=ds(0x286b, count=256)),
    'BA_2F57': dict(CALL_RECORD=arg(8, width=4, kind='MEMBER'), MODE=arg(6),
                    SAVED_MEMBER=loc(-6, width=4, mode='rw', kind='MEMBER'),
                    ANY_MATCH=loc(-1, mode='rw'), STAGED_LEVEL=loc(-2, mode='rw'),
                    MEMBER_LEVEL=obj(0x96, 'MEMBER', count=256, signed=True),
                    MEMBER_CLASS=obj(0x2e, 'MEMBER'), MEMBER_STRENGTH=obj(0x10, 'MEMBER')),
    '6A_0159': dict(CALL_RECORD=arg(6, width=4, kind='RECORD'), TAG_INDEX=loc(-1, mode='rw'),
                    TAG_ENTRY=obj(0x17, 'RECORD', mode='rw', count=256), TIER=obj(0x2c, 'RECORD', mode='w')),
    '86_328A': dict(MODE=arg(6), CALL_ITEM=ITEM, CALL_ACTOR=ACTOR,
                    MATCH_CODE=loc(-1, mode='rw'), TAG_INDEX=loc(-2, mode='rw'), MATCH_FOUND=loc(-3, mode='rw'),
                    ITEM_SPELL_SLOT=obj(0x3b, 'ITEM', mode='rw', count=256),
                    ITEM_SPELL_COUNT=obj(0x30, 'ITEM', mode='rw')),
}

FRAMES.update({
    '38_2C1C': (12, 10, 0), '7D_09E7': (20, 8, 1), '86_008A': (98, 6, 1),
    '7D_0000': (28, 4, 0), '6A_04A1': (30, 0, 0), '6A_13F1': (4, 4, 0), '86_0C20': (38, 10, 0),
})
FLAG = obj(0, 'FLAG', mode='rw')
NEXT_ITEM = obj(0x2a, 'ITEM', width=4, kind='ITEM')
FIELDS.update({
    '38_2C1C': dict(CALL_ACTOR=ACTOR, CALL_ITEM=ITEM,
                    ACTOR_LINK=obj(0x108, 'ACTOR', width=4, kind='LINK'),
                    LINK_TARGET=obj(0x0a, 'LINK', width=4, kind='TARGET'),
                    SAVED_TARGET=ds(0x6826, width=4, kind='TARGET', mode='rw'), PROBE_RESULT=loc(-1, mode='w')),
    '7D_09E7': dict(CALL_ACTOR=arg(6, width=4, kind='FLAG'), CALL_RECORD=arg(10, width=4, kind='RECORD'),
                    FLAG_VALUE=FLAG, FIRST_ITEM=obj(0xc8, 'RECORD', width=4, kind='ITEM'), NEXT_ITEM=NEXT_ITEM,
                    LOCAL_ITEM=loc(-8, width=4, mode='rw', kind='ITEM'),
                    SCRIBE_CURSOR_TEST=loc(-8, width=4, kind='ITEM'), TAG_INDEX=loc(-2, mode='rw'),
                    MATCH_FOUND=loc(-4, mode='rw'), ITEM_SPELL_SLOT=obj(0x3b, 'ITEM', count=256),
                    ITEM_TABLE=ds(0x31fb, count=128, stride=16), SCRIBE_CODE=loc(-3, mode='rw'),
                    SCRIBE_MARK=obj(0x32, 'RECORD', count=128, mode='w'), SCRIBE_RESULT=loc(-1, mode='rw')),
    '6A_04A1': dict(SELECTION_FOUND=loc(-4, mode='rw'), SELECTION=loc(-2, width=2, mode='w'),
                    FIRST_TARGET=ds(0x6db5, width=4, kind='TARGET', mode='w'),
                    LOCAL_KEY=loc(-6, mode='rw'), OTHER_KEY=loc(-3), LIVE_MEMBER=MEMBER),
    '6A_13F1': dict(CALL_RECORD=arg(6, width=4, kind='FLAG'), FLAG_VALUE=FLAG,
                    LOCAL_KEY=loc(-1, mode='rw'), OTHER_KEY=loc(-2), LIVE_MEMBER=MEMBER),
    '86_008A': dict(MODE=arg(10), CALL_RECORD=arg(6, width=4, kind='POSITION'),
                    POSITION_VALUE=obj(0, 'POSITION', width=2, mode='rw'),
                    PRIMARY_TEXT=loc(-0x5b, mode='w'), SECONDARY_TEXT=loc(-0x32, mode='w'),
                    BOX_HEIGHT=loc(-0x5e, mode='rw'), BOX_SELECT=loc(-0x60, mode='rw'),
                    BOX_ACTIVE=loc(-0x61, mode='w'), LOCAL_KEY=loc(-0x5f, mode='rw'),
                    PICKED=loc(-5, width=4, mode='rw', kind='ITEM'), ENTRY_LIST=ds(0x4766, width=4, kind='ITEM'),
                    ENTRY_CURSOR=loc(-9, width=4, mode='rw', kind='ITEM'), ENTRY_HIDE=obj(0x29, 'ITEM'),
                    NEXT_ITEM=NEXT_ITEM, CHOICE_COUNT=loc(-0x5d, mode='rw'), CHOICE_BYTE=loc(-1, mode='rw'),
                    CHOICE_TABLE=ds(0x476a, count=256), POINTER_TABLE=ds(0x477f, width=4, kind='ITEM', count=256, stride=4),
                    CHOICE_POINTER=ds(0x6b80, width=4, mode='w', kind='ITEM')),
    '7D_0000': dict(GAME_MODE=ds(0x49f3), ANY_MATCH=loc(-11, mode='rw'), TAG_INDEX=loc(-2, mode='rw'),
                    PARTY_FLAG=ds(0x471d, count=256, mode='rw'), CONFIG_PTR=ds(0x49d6, width=4, kind='CONFIG'),
                    CONFIG_LIMIT=obj(0x67c, 'CONFIG', width=2), BASE_AMOUNT=arg(8), STEP_COUNT=arg(6),
                    SCALE=ds(0x363a, width=2, count=128, stride=2), EFFECT_INDEX=loc(-1, mode='rw'),
                    AMOUNT=loc(-5, width=2, mode='rw'), CHUNK=loc(-3, mode='rw'),
                    PARTY_LIST=ds(0x5d96, width=4, kind='MEMBER'), PARTY_CURSOR=loc(-9, width=4, mode='rw', kind='MEMBER'),
                    PARTY_NEXT=obj(0x104, 'MEMBER', width=4, kind='MEMBER'),
                    EFFECT_HEAD=obj(0x7f, 'MEMBER', width=4, kind='NODE'),
                    EFFECT_NEXT=obj(5, 'NODE', width=4, kind='NODE'),
                    EFFECT_CURSOR=loc(-0x1b, width=4, mode='rw', kind='NODE'),
                    EFFECT_TAIL=loc(-0x0f, width=4, mode='rw', kind='NODE'),
                    EFFECT_PREVIOUS=loc(-0x13, width=4, mode='rw', kind='NODE'),
                    EFFECT_SAVED_NEXT=loc(-0x17, width=4, mode='rw', kind='NODE'),
                    EMPTY_HEAD_NEXT=part('empty_head', 5, width=4, kind='NODE'), AT_TAIL=loc(-10, mode='rw'),
                    EFFECT_KEY=obj(0, 'NODE'), DURATION=obj(1, 'NODE', width=2, mode='rw')),
    '86_0C20': dict(LIVE_MEMBER=MEMBER, SAVED_MEMBER=loc(-9, width=4, mode='rw', kind='MEMBER'),
                    RUN_LOOP=loc(-1, mode='rw'), GAME_MODE=ds(0x49f3), CALL_SPELL=arg(14), CALL_SECOND=arg(12),
                    SPELL_READY=ds(0x3201, count=256, stride=16), PROMPT_ENABLED=ds(0x6dbf),
                    CALL_RECORD=arg(6, width=4, kind='FLAG'), FLAG_VALUE=FLAG, MODE=arg(10, mode='rw'),
                    COORD_X=loc(-3, mode='rw'), COORD_Y=loc(-4, mode='rw'), EFFECT_INDEX=loc(-5, mode='rw'),
                    TARGET_X=ds(0x6db9), TARGET_Y=ds(0x6dba), SPELL_ID=ds(0x681b, mode='rw'),
                    EFFECT_BUSY=ds(0x6820, mode='w'), ACTOR_LINK=obj(0x108, 'MEMBER', width=4, kind='LINK'),
                    PRESENTATION_FIELD=obj(9, 'LINK')),
})

# In these read-through source positions 0000:0000 is a legacy address, not
# an absence test. A token for that address still carries the exact field,
# role, generation and origin. No caller can dereference a typed nil token.
ZERO_VIEWS = {
    '38_2C1C': frozenset(('CALL_ACTOR', 'ACTOR_LINK')),
    '5E_3A86': frozenset(('CALL_ITEM', 'CALL_ACTOR', 'ACTIVE_SLOT_MEMBER')),
    '7D_09E7': frozenset(('CALL_ACTOR', 'CALL_RECORD')),
    '86_008A': frozenset(('CALL_RECORD',)),
    '7D_0000': frozenset(('CONFIG_PTR',)),
    '86_328A': frozenset(('CALL_ITEM',)),
    '6A_13F1': frozenset(('CALL_RECORD',)),
}
