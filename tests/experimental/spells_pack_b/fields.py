"""Source-derived field and frame grants. Used only by the test bridge."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Grant:
    where: str
    off: int
    width: int
    mode: str
    stride: int
    count: int
    roles: tuple
    yields: str
    stores: tuple


def part(where, off, w=1, mode='r', stride=0, count=1, roles='', yields='', stores=''):
    return Grant(where,off,w,mode,stride,count,tuple(roles.split()),yields,tuple(stores.split()))


def ds(off,w=1,mode='r',stride=0,count=1,yields='',stores=''):
    return part('ds',off,w,mode,stride,count,yields=yields,stores=stores)


def local(off,w=1,mode='rw',stride=0,count=1,yields='',stores=''):
    return part('local',off,w,mode,stride,count,yields=yields,stores=stores)


def arg(off,w=1,yields=''):
    return part('arg',off,w,yields=yields)


def obj(off,roles,w=1,mode='r',stride=0,count=1,yields=''):
    return part('obj',off,w,mode,stride,count,roles,yields)


MEMBER=arg(12,4,'member')
ITEM=arg(8,4,'item')
ACTIVE=ds(0x5d92,4,yields='active')
TARGET=ds(0x6c95,4,yields='target')
SPELL=ds(0x681b)
BUSY=ds(0x6820,mode='w')
FLAGS=ds(0x6819)
CHECK=ds(0x6822,mode='rw')
INDEXED_TARGET=ds(0x6c91,4,'rw',4,256,yields='target',stores='candidate')
COUNT=ds(0x6c94,mode='rw')
POSITION=dict(POSITION_X=ds(0x6db9),POSITION_Y=ds(0x6dba))
FIELDS={
    '0038_2DE4':{}, '0038_2992':{}, '0038_2976':{},
    '0038_017F':dict(MEMBER=MEMBER), '0038_1472':dict(MEMBER=MEMBER),
    '0038_3134':dict(MEMBER=MEMBER,ITEM=ITEM,GATE=arg(6),SAVED=local(-4,4,yields='saved-item',stores='item'),
                     STATUS_10=obj(0x10,'member'),BYTE_34=obj(0x34,'saved-item',mode='w')),
    '0038_2866':dict(MEMBER=MEMBER,ITEM=ITEM,BYTE_32=obj(0x32,'member'),PAYLOAD=obj(3,'item'),REPLY_BYTE=local(-1)),
    '0038_27D9':dict(MEMBER=MEMBER,DAMAGE_FLAGS=FLAGS),
    '0038_12B2':dict(MEMBER=MEMBER,ITEM=ITEM,INPUT_A=arg(6),PAYLOAD=obj(3,'item'),BYTE_10E=obj(0x10e,'member'),
                     LOCAL_BIT=local(-1),CHECK_COUNTER=CHECK,CHECK_PARTNER=ds(0x6816,mode='rw')),
    '0038_1086':dict(BYTE_32=obj(0x32,'selected')),
    '0038_1699':dict(MEMBER=MEMBER),
    '0038_2AE6':dict(BYTE_32=obj(0x32,'selected'),PENDING_DAMAGE=ds(0x6818,mode='rw')),
    '0038_1168':dict(MEMBER=MEMBER,ITEM=ITEM,PAYLOAD=obj(3,'item'),BYTE_11B=obj(0x11b,'member'),
                     DAMAGE_FLAGS=ds(0x6819,mode='w'),GAME_MODE=ds(0x49f3)),
    '0038_1276':dict(ACTIVE=ACTIVE,BYTE_9F=obj(0x9f,'active'),CHECK_COUNTER=CHECK),
    '0038_2610':dict(MEMBER=MEMBER,ITEM=ITEM,PAYLOAD_FLAG=obj(4,'item',mode='w'),BYTE_10D=obj(0x10d,'member')),
    '001E_083A':dict(ACTIVE=ACTIVE,TARGET=ds(0x6c95,4,'w',stores='active'),
                     VISITOR=local(-5,4,yields='inventory',stores='inventory'),
                     INVENTORY_HEAD=obj(0xc8,'active',4,yields='inventory'),
                     INVENTORY_NEXT=obj(0x2a,'inventory',4,yields='inventory'),INVENTORY_MARK=obj(0x36,'inventory'),
                     PROMPT_AUX=local(-0x109),ANSWER=local(-0x10a),WALK_FOUND=local(-1)),
    '0086_10E9':dict(SPELL_ID=SPELL), '0086_2F99':dict(SPELL_ID=SPELL), '0086_1190':dict(SPELL_ID=SPELL),
    '0038_31A2':{},
    '0086_266B':dict(**POSITION, SPELL_ID=SPELL,EFFECT_BUSY=BUSY,LOCAL_A=local(-1),
                     SCAN_INDEX=local(-2),SCAN_COUNT=local(-3),CONFIG=ds(0x49d2,4,yields='area-config'),
                     FLAG_WORD=obj(0x1cc,'area-config',2),CANDIDATE_COUNT=ds(0x671a),
                     CANDIDATE_CODE=ds(0x6718,stride=3,count=256),
                     CANDIDATE_REF=ds(0x65b9,4,stride=4,count=256,yields='candidate'),
                     TARGET_SLOT=INDEXED_TARGET,TARGET_COUNT=COUNT),
    '0086_12A5':dict(SPELL_ID=SPELL,PAIR_FIRST=ds(0x4844,mode='rw'),PAIR_SECOND=ds(0x4845,mode='rw'),
                     TARGET=TARGET,REPLY_BYTE=local(-1,mode='r')),
    '009E_1656':dict(MEMBER=arg(22,4,'member'),INPUT_TEXT=arg(6,4,'message'),
                     INPUT_A=arg(10),INPUT_C=arg(12),INPUT_B=arg(14),INPUT_D=arg(16),
                     INPUT_VALUE=arg(18,2),INPUT_KEY=arg(20),PENDING_EFFECT=ds(0x6817,mode='rw'),
                     FOUND=local(-45,4,'r',yields='effect-node'),NODE_WORD=obj(1,'effect-node',2),
                     LOCAL_TEXT_LEN=local(-41,mode='r')),
    '0086_044E':dict(SELECTOR=arg(6),ACTIVE=ACTIVE,OBJECT=ds(0x6b80,4,yields='object'),
                     BYTE_96=obj(0x96,'active'),CAT_INDEX=obj(0x2e,'object'),ITEM_GATE=obj(0x35,'object',mode='rw'),
                     ITEM_CODE=obj(0x3b,'object',stride=1,count=256),CATEGORY=ds(0x5582,stride=16,count=256),
                     OBJECT_COUNT=ds(0x4843,mode='rw'),OBJECT_SLOT=ds(0x477f,4,'w',4,256,stores='object'),
                     SCAN_INDEX=local(-1)),
    '009E_10E4':dict(INPUT_A=arg(6),SELECTOR=arg(8),LOCAL_RESULT=local(-1)),
    '005E_0123':dict(MEMBER=arg(6,4,'member'),BYTE_11C=obj(0x11c,'member'),BYTE_10E=obj(0x10e,'member'),
                     CONFIG=ds(0x49d6,4,yields='adjust-config'),ADJUSTMENT=obj(0x6e4,'adjust-config',2),
                     SAVED_BYTE=local(-2),REPLY_BYTE=local(-1),ADJUST_FLAG=ds(0x681d,mode='w'),
                     ADJUSTED_VALUE=ds(0x681a,mode='rw')),
    '009E_115C':dict(MEMBER=arg(14,4,'member'),OUTPUT_REF=arg(6,4,'output'),INPUT_A=arg(10),INPUT_C=arg(12),
                     STATUS_10=obj(0x10,'member',mode='rw'),STATUS_16=obj(0x16,'member',mode='rw'),
                     LOCAL_A=local(-10),LOCAL_B=local(-11),LOCAL_OLD_CODE=local(-12),REPLY_BYTE=local(-1),
                     LOCAL_RESULT=obj(0,'output',mode='w'),FOUND=local(-9,4,yields='found-node',stores='effect-node'),
                     VISITOR=local(-5,4,yields='effect-node',stores='effect-node'),EFFECT_HEAD=obj(0x7f,'member',4,yields='effect-node'),
                     NODE_NEXT=obj(5,'effect-node',4,yields='effect-node'),NODE_KEY=obj(0,'effect-node'),
                     PAYLOAD=obj(3,'effect-node found-node',mode='rw')),
    '0086_151B':dict(SPELL_ID=SPELL,EFFECT_BUSY=BUSY,PAIR_FIRST=ds(0x4844,mode='rw'),PAIR_SECOND=ds(0x4845,mode='rw'),
                     TARGET_COUNT=COUNT,TARGET_SLOT=INDEXED_TARGET,SCAN_COUNT=local(-6),SCAN_INDEX=local(-1),
                     BYTE_73=obj(0x73,'target'),BYTE_2E=obj(0x2e,'target'),BYTE_10C=obj(0x10c,'target')),
    '007D_0B0A':dict(PARTY=ds(0x5d96,4,yields='party'),VISITOR=local(-6,4,yields='party',stores='party'),
                     PARTY_NEXT=obj(0x104,'party',4,yields='party'),BYTE_2C=obj(0x2c,'party'),
                     SCAN_INDEX=local(-1),REPLY_BYTE=local(-2),EMPTY=local(-7),RECORD_DELAY=ds(0x6dcf,mode='rw',stride=1,count=256)),
    '0086_295B':dict(ACTIVE=ACTIVE,GATE=arg(6),INPUT_A=arg(8),INPUT_B=arg(10),INPUT_C=arg(12),
                     POSITION_X=ds(0x6db9,mode='rw'),POSITION_Y=ds(0x6dba,mode='rw'),EFFECT_BUSY=BUSY,
                     RAY_CX=local(-4),RAY_CY=local(-6),RAY_STEP=local(-2),RAY_DISTANCE=local(-28),
                     RAY_SOURCE_X=local(-53),RAY_SOURCE_Y=local(-54),RAY_PREV_Y=local(-55),RAY_PREV_X=local(-56),
                     RAY_DIRECTION=local(-57),RAY_HIT=local(-58),RAY_OK=local(-59),RAY_FLAG=local(-60),
                     RAY_CELL_A=local(-61),RAY_CELL_B=local(-62),RAY_CELL_CODE=local(-63),RAY_REMAINING=local(-64),
                     RAY_CATEGORY=ds(0x2744,stride=4,count=256),
                     RAY_OUTBOUND=local(-26,2,stride=2,count=4),RAY_INBOUND=local(-52,2,stride=2,count=4)),
}

FRAME={
    '0038_2DE4':(0,10),'0038_017F':(0x10,10),'0038_1472':(0,10),'0038_3134':(0x1e,10),
    '0038_2866':(2,10),'0038_27D9':(0,10),'0038_12B2':(2,10),'0038_1086':(0,10),
    '0038_2976':(0,10),'0038_1699':(0,10),'0038_2AE6':(4,10),'0038_1168':(4,10),
    '0038_2992':(0,10),'0038_1276':(0,10),'0038_2610':(0x0c,10),
    '001E_083A':(0x11a,0),'0086_10E9':(0x0c,0),'0038_31A2':(0,0),'0086_295B':(0x40,8),
    '0086_266B':(4,0),'0086_2F99':(0x0e,0),'0086_12A5':(0x0e,0),'009E_1656':(0x3c,20),
    '0086_044E':(6,2),'0086_1190':(2,0),'009E_10E4':(2,4),'005E_0123':(2,4),
    '009E_115C':(0x0c,12),'0086_151B':(0x12,0),'007D_0B0A':(8,0),
}
