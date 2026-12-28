"""Fixed, bounded Pack F projection. Only this side knows DOS addressing."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Grant:
    space: str
    offset: int
    width: int = 1
    mode: str = 'r'
    owner: str = 'ROOT'
    result: str = 'ROOT'
    count: int = 1
    stride: int = 1
    signed: bool = False
    zero: bool = False
    unchecked: bool = False


def ds(o, **kw): return Grant('ds', o, **kw)
def at(o, **kw): return Grant('arg', o, **kw)
def loc(o, **kw): return Grant('loc', o, **kw)
def obj(o, owner, **kw): return Grant('obj', o, owner=owner, **kw)
def p(fn, o, result, **kw): return fn(o, width=4, result=result, **kw)
def addr(o, result='LOCAL_TEXT', **kw): return Grant('addr', o, width=0, result=result, **kw)
def table(o): return ds(o, count=256, stride=16)


# Local allocation, callee argument cleanup, declared return width.
FRAMES = {
    '38_0233': (14,10,0), '38_05EB': (0,10,0), '38_09C0': (14,10,0),
    '38_0A65': (12,10,0), '38_0B1B': (10,10,0), '38_0BCF': (0,10,0),
    '38_14EB': (0,10,0), '38_18B5': (0,10,0), '38_1935': (14,10,0),
    '38_1A19': (0,10,0), '38_1BA8': (30,10,0), '38_23A4': (0,10,0),
    '38_23C2': (0,10,0), '38_2730': (2,10,0), '38_2901': (0,10,0),
    '38_2F57': (22,10,0), '5E_2414': (26,8,0), '86_08C3': (50,14,0),
    '86_1B11': (42,0,0), '86_1F41': (20,0,0), '86_206F': (20,0,0),
    '86_2764': (44,8,0), '86_2C09': (10,0,0), '86_2E4D': (12,0,0),
    '86_3092': (0,0,0), '9E_0026': (8,10,0), '9E_02FA': (4,6,0),
    '9E_1081': (14,6,1),
}

record = p(at,12,'RECORD',zero=True)
payload = p(at,8,'PAYLOAD',zero=True)
fields = p(obj,0x108,'FIELDS',owner='RECORD',zero=True)
fields_target = p(obj,0x0a,'TARGET',owner='FIELDS',zero=True)
current_target = p(ds,0x6826,'TARGET',mode='rw',zero=True)
selected = p(ds,0x5d92,'RECORD',zero=True)
effect_record = p(ds,0x6c95,'RECORD',zero=True)
spell = ds(0x681b)
flags = ds(0x6819,mode='w')
effect_gate = ds(0x681f,mode='rw')
payload_gate = ds(0x6820,mode='rw')
mode = ds(0x49f3,mode='rw')
count = ds(0x6c94,mode='rw')
head = p(ds,0x5d96,'NODE')
next_member = p(obj,0x104,'NODE',owner='NODE',unchecked=True)
next_effect = p(obj,5,'NODE',owner='NODE',mode='rw',unchecked=True)
level = obj(0x96,'RECORD',count=256,signed=True)
record_record_fields = dict(RECORD_ARG=record, RECORD_FIELDS=fields)
linked = dict(**record_record_fields, FIELDS_TARGET=fields_target, CURRENT_TARGET=current_target)
level_drain = dict(**record_record_fields, FIELDS_TARGET=fields_target)
payload_test = dict(RECORD_ARG=record, PAYLOAD_ARG=payload, PAYLOAD_BYTE=obj(3,'PAYLOAD'))
match_a = obj(0x10,'RECORD')
match_b = obj(0x16,'RECORD')
local_text_copy = dict(COPY_ARG=p(at,6,'TEXT',zero=True),COPY_LOCAL=addr(-0x29))

FIELDS = {
    '38_0233': dict(RECORD_ARG=record,TEXT_LOCAL=addr(-14),RECORD_CON=obj(0x14,'RECORD',mode='rw'),
                    RECORD_LEVEL=level,RECORD_VALUE=obj(0x32,'RECORD',mode='rw'),RECORD_BASE=obj(0xb1,'RECORD'),
                    RECORD_GATE=obj(0x11b,'RECORD',mode='rw'),DELTA_LOCAL=loc(-1,mode='rw'),
                    WEIGHT_LOCAL=loc(-2,mode='rw'),INDEX_LOCAL=loc(-3,mode='rw')),
    '38_05EB': dict(**payload_test,RECORD_GATE=obj(0x11b,'RECORD'),DAMAGE_FLAGS=flags,
                    GAME_MODE=ds(0x49f3),LIVE_MEMBER=p(ds,0x5d92,'MEMBER',zero=True)),
    '38_09C0': dict(RECORD_ARG=record,PAYLOAD_ARG=payload,PAYLOAD_BYTE=obj(3,'PAYLOAD',mode='rw'),
                    TEXT_LOCAL=addr(-14),CURRENT_SPELL=spell,PAYLOAD_GATE=ds(0x6820)),
    '38_0A65': dict(**record_record_fields,TEXT_LOCAL=addr(-12),FIELDS_FIRST=obj(1,'FIELDS',mode='w'),
                    FIELDS_SECOND=obj(2,'FIELDS',mode='rw'),RECORD_LIMIT=obj(0x112,'RECORD',mode='rw'),
                    RECORD_LIMIT_MIRROR=obj(0x111,'RECORD',mode='w'),SELECTED_RECORD=selected),
    '38_0B1B': dict(RECORD_ARG=record,PAYLOAD_ARG=payload,TEXT_LOCAL=addr(-10),PAYLOAD_ACTIVE=obj(4,'PAYLOAD',mode='w'),
                    EFFECT_GATE=ds(0x681f),PAYLOAD_BYTE=obj(3,'PAYLOAD'),RECORD_NIBBLE=obj(0x10e,'RECORD',mode='w'),
                    RECORD_TOGGLE=obj(0x10f,'RECORD',mode='w'),RECORD_MARK=obj(0x76,'RECORD',mode='w'),
                    RECORD_LEVEL=level,RECORD_LEVEL_COPY=obj(0x6b,'RECORD',mode='w'),RECORD_SIZE=obj(0x72,'RECORD',mode='w'),
                    RECORD_SENTINEL=obj(0x84,'RECORD',mode='rw'),RECORD_CLEAR=obj(0x9f,'RECORD',mode='w')),
    '38_0BCF': dict(TAG_FIRST=at(14,width=2),TAG_SECOND=at(12,width=2),TAG_THIRD=at(10,width=2),
                    TAG_FOURTH=at(8,width=2),TAG_INPUT=at(6)),
    '38_14EB': dict(**payload_test),
    '38_18B5': dict(**linked),
    '38_1935': dict(**linked,TARGET_GATE=obj(0x10,'TARGET'),TEXT_LOCAL=addr(-13)),
    '38_1A19': dict(**level_drain,DAMAGE_FLAGS=flags),
    '38_1BA8': dict(RECORD_ARG=record,LIST_HEAD=head,CURSOR_LOCAL=p(loc,-4,'NODE',mode='rw'),
                    NODE_NEXT=next_member,NODE_GATE=obj(0x10d,'NODE',unchecked=True),NODE_KEY=obj(0x10e,'NODE',unchecked=True),
                    NODE_KIND=obj(0x2e,'NODE',unchecked=True),BONUS_TABLE=ds(0x6814,count=256,signed=True),
                    BONUS_LOCAL=loc(-5,mode='rw'),SAVED_LOCAL=loc(-6,mode='rw'),TEXT_LOCAL=addr(-29)),
    '38_23A4': dict(**level_drain),
    '38_23C2': dict(**level_drain),
    '38_2730': dict(**record_record_fields,RECORD_STATE=obj(0x10c,'RECORD'),FIELDS_COUNT=obj(14,'FIELDS'),
                    COUNT_LOCAL=loc(-1,mode='rw'),PAYLOAD_ARG=payload,PAYLOAD_ACTIVE=obj(4,'PAYLOAD',mode='w')),
    '38_2901': dict(RECORD_ARG=record),
    '38_2F57': dict(RECORD_ARG=record,MODE_ARG=at(6),RECORD_LIST=p(obj,0x7f,'NODE',owner='RECORD'),
                    RECORD_MATCH_FIRST=match_a,RECORD_MATCH_SECOND=match_b,CURSOR_LOCAL=p(loc,-9,'NODE',mode='rw'),
                    DONE_LOCAL=loc(-5,mode='rw'),MATCH_LOCAL=loc(-4,mode='rw'),NODE_KEY=obj(0,'NODE',unchecked=True),
                    NODE_NEXT=next_effect,OUTPUT_LOCAL=addr(-2,'LOCAL_OUTPUT',count=2,stride=-1),
                    OUTPUT_BYTE=loc(-2,count=2,stride=-1),PAIR_EFFECT_OUTPUT=addr(-1,'LOCAL_OUTPUT'),
                    PAIR_EFFECT_BYTE=loc(-1),TEXT_LOCAL=addr(-21),GAME_MODE=mode,REDRAW=ds(0x6821,mode='w')),
    '5E_2414': dict(SELECTED_RECORD=selected,RECORD_LOCAL=p(loc,-10,'RECORD',mode='rw',zero=True),
                    SELECT_BYTE_LOCAL=loc(-6,mode='w'),SELECT_WORD_LOCAL=loc(-5,width=2,mode='w'),
                    OUTPUT_ARG=p(at,6,'LOCAL_OUTPUT',zero=True),OUTPUT_BYTE=obj(0,'LOCAL_OUTPUT',mode='w'),
                    INDEX_ARG=at(12),INDEX_LOCAL=loc(-1,mode='rw'),MODE_ARG=at(10),
                    OUTPUT_LOCAL=addr(-5,'LOCAL_OUTPUT',count=2,stride=-1),TEXT_LOCAL=addr(-25,count=2,stride=-1),
                    SELECTION_ENTRY=table(0x3205),SELECTION_COST=table(0x3206),DIVISOR_LOCAL=loc(-3,mode='rw'),
                    RECORD_FIELDS=fields,FIELDS_INDEX=obj(0,'FIELDS',mode='w'),FIELDS_QUANTITY=obj(3,'FIELDS',mode='rw')),
    '86_08C3': dict(**local_text_copy,OPTION_ARG=at(10,mode='rw',count=4,stride=2),DAMAGE_FLAGS=flags,
                    TARGET_COUNT=ds(0x6c94),INDEX_ARG=at(18),SAVED_LOCAL=loc(-0x2a,mode='rw'),
                    INDEX_LOCAL=loc(-0x2b,mode='rw'),LIMIT_LOCAL=loc(-0x31,mode='rw'),
                    TARGET_TABLE=p(ds,0x6c91,'NODE',count=256,stride=4),CURSOR_LOCAL=p(loc,-0x2f,'NODE',mode='rw',zero=True),
                    TARGET_BONUS_GATE=table(0x3202),TARGET_BONUS_TYPE=table(0x3203),TARGET_EFFECT=table(0x3204),
                    FLAG_LOCAL=loc(-0x30,mode='rw'),CURRENT_SPELL=spell,BASE_RANGE=table(0x31fc),SELECTED_RECORD=selected,
                    RECORD_LIMIT_MIRROR=obj(0x111,'NODE')),
    '86_1B11': dict(PAYLOAD_GATE=ds(0x6820,mode='w'),CURRENT_SPELL=spell,SAVED_LOCAL=loc(-0x10,mode='rw'),
                    COUNT_LOCAL=loc(-0x0e,mode='rw'),SPECIAL_HEAD=p(ds,0x6dbb,'NODE',mode='rw'),
                    CURSOR_LOCAL=p(loc,-8,'NODE',mode='rw'),SCAN_LOCAL=p(loc,-4,'NODE',mode='rw'),
                    NODE_NEXT=p(obj,4,'NODE',owner='NODE',mode='rw',unchecked=True),
                    NODE_OWNER=p(obj,0,'RECORD',owner='NODE',mode='rw',unchecked=True,zero=True),
                    SELECTED_RECORD=selected,NODE_COUNT=obj(0x12,'NODE',mode='w',unchecked=True),
                    BASE_X=ds(0x6db9),BASE_Y=ds(0x6dba),NODE_X=obj(0x10,'NODE',mode='rw',unchecked=True),
                    NODE_Y=obj(0x11,'NODE',mode='rw',unchecked=True),DIRECTION_TABLE=ds(0x290d,count=256),
                    DIRECTION_LOCAL=loc(-0x12,mode='rw'),DELTA_X_TABLE=ds(0x2736,count=256),DELTA_Y_TABLE=ds(0x273f,count=256),
                    INDEX_LOCAL=loc(-0x11,mode='rw'),IDS_LOCAL=loc(-0xd,mode='rw',count=256),
                    CELL_LOCAL=loc(-0xf,mode='rw'),OUTPUT_LOCAL=addr(-0xd,'LOCAL_OUTPUT',count=13),
                    AREA_CELL_OUTPUT=addr(-0xf,'LOCAL_OUTPUT'),
                    CELL_TYPE_TABLE=ds(0x2744,count=256,stride=4),NODE_GATE=obj(0x0b,'NODE',mode='rw',count=256,unchecked=True),
                    NODE_KEY=obj(7,'NODE',mode='rw',count=256,unchecked=True),MAP_GRID=p(ds,0x6716,'TABLE',zero=True),
                    GRID_CELL=obj(7,'TABLE',mode='w',count=65536),TILE_COUNT=ds(0x6715),LIMIT_LOCAL=loc(-0x13,mode='rw'),
                    TILE_X=ds(0x66da,count=256,stride=7),TILE_Y=ds(0x66db,count=256,stride=7),
                    TILE_VALUE=ds(0x66dc,count=256,stride=7),TRIGGER_TABLE=p(ds,0x65b9,'RECORD',count=256,stride=4,zero=True),
                    TEXT_LOCAL=addr(-0x2a)),
    '86_1F41': dict(EFFECT_RECORD=effect_record,RECORD_LOCAL=p(loc,-4,'RECORD',mode='rw',zero=True),
                    BONUS_LOCAL=loc(-5,mode='rw'),RECORD_LEVEL=level,ROLL_LOCAL=loc(-6,mode='rw'),
                    RECORD_MATCH_FIRST=match_a,RECORD_MATCH_SECOND=match_b,LIMIT_LOCAL=loc(-7,mode='rw'),
                    OUTPUT_LOCAL=addr(-8,'LOCAL_OUTPUT'),OUTPUT_BYTE=loc(-8),TEXT_LOCAL=addr(-20),CURRENT_SPELL=spell),
    '86_206F': dict(PAYLOAD_GATE=ds(0x6820,mode='w'),CURRENT_SPELL=spell,REMAINING_LOCAL=loc(-3,mode='rw'),
                    TARGET_COUNT=ds(0x6c94,mode='w'),LIST_HEAD=head,CURSOR_LOCAL=p(loc,-7,'NODE',mode='rw'),
                    RECORD_STATE=obj(0x10c,'NODE',mode='rw',unchecked=True),RECORD_CLEAR=obj(0x9f,'NODE',mode='rw',unchecked=True),
                    RECORD_NIBBLE=obj(0x10e,'NODE RECORD',mode='rw',unchecked=True),DELTA_LOCAL=loc(-2,mode='rw'),
                    SELECTED_RECORD=selected,RECORD_TOGGLE=obj(0x10f,'NODE',mode='w',unchecked=True),
                    RECORD_MARK=obj(0x76,'NODE',mode='w',unchecked=True),RECORD_LEVEL_COPY=obj(0x6b,'NODE',mode='w',unchecked=True),
                    RECORD_SIZE=obj(0x72,'NODE',mode='w',unchecked=True), INDEX_LOCAL=loc(-1,mode='rw'),
                    RECORD_CLEAR_RANGE=obj(0x17,'NODE',mode='w',count=256,unchecked=True),
                    RECORD_SENTINEL=obj(0x84,'NODE',mode='rw',unchecked=True),GAME_MODE=ds(0x49f3),
                    RECORD_FIELDS=p(obj,0x108,'FIELDS',owner='NODE',zero=True,unchecked=True),
                    FIELDS_TARGET=p(obj,0x0a,'TARGET',owner='FIELDS',mode='w'),
                    RECORD_VALUE=obj(0x32,'NODE',unchecked=True),TEXT_LOCAL=addr(-0x13),NODE_NEXT=next_member),
    '86_2764': dict(**local_text_copy,PAYLOAD_GATE=ds(0x6820,mode='w'),CURRENT_SPELL=spell,
                    REMAINING_LOCAL=loc(-0x2a,mode='rw'),TARGET_COUNT=ds(0x6c94),LIMIT_LOCAL=loc(-0x2c,mode='rw'),
                    INDEX_LOCAL=loc(-0x2b,mode='rw'),TARGET_TABLE=p(ds,0x6c91,'RECORD',count=256,stride=4,mode='rw'),
                    RECORD_NIBBLE=obj(0x10e,'RECORD',unchecked=True),MODE_ARG=at(10),SELECTOR_ARG=at(12)),
    '86_2C09': dict(SELECTED_RECORD=selected,TEXT_LOCAL=addr(-10)),
    '86_2E4D': dict(EFFECT_RECORD=effect_record,EFFECT_GATE=effect_gate,TEXT_LOCAL=addr(-11)),
    '86_3092': {},
    '9E_0026': dict(TARGET_ARG=p(at,6,'NODE'),CURSOR_LOCAL=p(loc,-8,'NODE',mode='rw'),
                    RECORD_ARG=record,RECORD_LIST=p(obj,0x7f,'NODE',owner='RECORD',mode='rw'),
                    NODE_KEY=obj(0,'NODE',unchecked=True),MODE_ARG=at(10),NODE_GATE=obj(4,'NODE',unchecked=True),
                    NODE_NEXT=next_effect,SCAN_LOCAL=p(loc,-4,'NODE',mode='rw')),
    '9E_02FA': dict(SELECTOR_ARG=at(10),TARGET_ARG=p(at,6,'TARGET',zero=True)),
    '9E_1081': dict(RESULT_LOCAL=loc(-1,mode='rw'),TARGET_ARG=p(at,8,'TARGET',zero=True),MODE_ARG=at(6),
                    OUTPUT_LOCAL=addr(-5,'LOCAL_OUTPUT'),OUTPUT_TARGET=p(loc,-5,'TARGET',zero=True),TEXT_LOCAL=addr(-14)),
}
