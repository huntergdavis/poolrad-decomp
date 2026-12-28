"""Source-derived field grants for the test bridge; never used by the C bodies."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Field:
    origin: str
    offset: int
    width: int = 1
    mode: str = "r"
    stride: int = 0
    low: int = 0
    high: int = 0


def ds(offset, width=1, mode="r", stride=0, low=0, high=0):
    return Field("data", offset, width, mode, stride, low, high)


def local(offset, width=1, mode="rw"):
    return Field("local", offset, width, mode)


def arg(offset, width=1):
    return Field("argument", offset, width)


def obj(offset, width=1, mode="r", stride=0, low=0, high=0):
    return Field("object", offset, width, mode, stride, low, high)


BOOK_ROW = ds(0x31fa, stride=16, high=255)
BOOK_COL = ds(0x31fb, stride=16, high=255)
BOOK_SLOT = obj(0x17, mode="rw", stride=1, high=255)
BOOK_CAPACITY = obj(0xb1, stride=1, low=-512, high=508)
MEMBER = ds(0x5d92, 4)
INPUT = arg(12, 4)
ITEM = arg(8, 4)
IN_PROGRESS = ds(0x681f, mode="rw")
CURRENT_SPELL = ds(0x681b)
FLAGS = ds(0x6819)
TREATMENT = dict(TREATMENT_ANSWER=local(-0x105), TREATMENT_AUXILIARY=local(-0x104))
BOOK = dict(CURRENT_MEMBER=MEMBER, SPELL_ROW=BOOK_ROW, SPELL_COLUMN=BOOK_COL,
            BOOK_CAPACITY=BOOK_CAPACITY, BOOK_SLOT=BOOK_SLOT, BOOK_DONE=local(-1),
            BOOK_CONFIRM=local(-2, mode="r"), BOOK_DIRTY=local(-3), BOOK_SELECTION=local(-4))
FIELDS = {
    "001E_0751": dict(**TREATMENT, EFFECT_IN_PROGRESS=IN_PROGRESS, TREATMENT_FOUND=local(-0x106)),
    "001E_0249": dict(**TREATMENT),
    "001E_0928": dict(**TREATMENT, CURRENT_MEMBER=MEMBER, TREATMENT_STATUS=obj(0x10c, mode="rw"),
                      TREATMENT_READY=obj(0x10d, mode="w"), MEMBER_FLAG_11B=obj(0x11b, mode="w")),
    "0038_19D9": dict(INPUT_MEMBER=INPUT, INPUT_ITEM=ITEM, MEMBER_FLAG_11B=obj(0x11b),
                      EFFECT_PAYLOAD=obj(3), EFFECT_REQUEST_RESULT=local(-1, mode="w")),
    "0038_070F": dict(INPUT_MEMBER=INPUT, CHECK_LINK=obj(0x108, 4),
                      LINK_FLAG_1=obj(1, mode="w"), LINK_FLAG_2=obj(2, mode="rw")),
    "0038_29B6": {},
    "0038_319B": {},
    "0038_2A11": dict(DAMAGE_FLAGS=FLAGS),
    "0038_29D9": dict(DAMAGE_FLAGS=FLAGS),
    "0038_2984": {},
    "0038_29CB": {},
    "0038_1671": dict(INPUT_MEMBER=INPUT),
    "0038_2D88": dict(PENDING_DAMAGE=ds(0x6818, mode="rw"),
                      TARGET_BYTE_31=obj(0x31), TARGET_BYTE_32=obj(0x32)),
    "0038_2BC8": dict(CURRENT_MEMBER=MEMBER, MEMBER_LINK=obj(0xcc, 4), LINK_DISCRIMINANT=obj(0x2e)),
    "0038_1399": dict(EFFECT_IN_PROGRESS=ds(0x681f), INPUT_MEMBER=INPUT, INPUT_ITEM=ITEM,
                      MEMBER_CHARISMA=obj(0x15, mode="rw"), EFFECT_PAYLOAD=obj(3, mode="rw")),
    "0038_0947": dict(INPUT_MEMBER=INPUT, CHECK_LINK=obj(0x108, 4), CHECK_SUBJECT=obj(0x0a, 4),
                      CHECK_SCRATCH=ds(0x6826, 4, "rw"), CHECK_BYTE_9F=obj(0x9f),
                      CHECK_BYTE_6C=obj(0x6c), CHECK_INDEX=local(-1),
                      MODIFIED_CHECK=ds(0x6822, mode="rw")),
    "0038_16E6": dict(INPUT_MEMBER=INPUT),
    "0038_1AAA": dict(INPUT_MEMBER=INPUT, PARTY_HEAD=ds(0x5d96, 4),
                      PARTY_CURSOR=local(-4, 4), PARTY_NEXT=obj(0x104, 4),
                      PARTY_ELIGIBILITY=obj(0x10d), PARTY_MATCH_KEY=obj(0x10e),
                      PARTY_KIND=obj(0x73), PARTY_VARIANT_FLAG=local(-5)),
    "009E_0E52": dict(APPEND_HEADER=arg(14, 4), APPEND_NODE=local(-4, 4),
                      APPEND_CURSOR=local(-8, 4), EFFECT_LIST_HEAD=obj(0x7f, 4, "rw"),
                      EFFECT_NEXT=obj(5, 4, "rw"), EFFECT_KEY=obj(0, mode="w"),
                      EFFECT_WORD=obj(1, 2, "w"), EFFECT_BYTE_3=obj(3, mode="w"),
                      EFFECT_BYTE_4=obj(4, mode="w"),
                      APPEND_INPUT_KEY=arg(12), APPEND_INPUT_WORD=arg(10, 2),
                      APPEND_INPUT_BYTE_3=arg(8), APPEND_INPUT_BYTE_4=arg(6)),
    "0086_07D6": dict(GAME_MODE=ds(0x49f3), VALUE_SPELL=arg(6),
                      SPELL_SCALE=ds(0x31ff, stride=16, high=255),
                      SPELL_BASE=ds(0x31fe, stride=16, high=255)),
    "0086_1040": {},
    **{k: dict(CURRENT_SPELL=CURRENT_SPELL) for k in
       ("0086_302A", "0086_3058", "0086_2604", "0086_1162", "0086_1ACC")},
    "006A_025C": dict(CURRENT_MEMBER=MEMBER, SPELL_ROW=BOOK_ROW, SPELL_COLUMN=BOOK_COL,
                      BOOK_CAPACITY=BOOK_CAPACITY, BOOK_SLOT=obj(0x17, stride=1, high=20),
                      BOOK_COUNT=local(-2), BOOK_SCAN_INDEX=local(-3), BOOK_RESULT_LOW=local(-1)),
    "006A_090A": dict(**BOOK, BOOK_SAVED_SELECTION=local(-7, 2), BOOK_SCAN_INDEX=local(-5)),
    "006A_0B5B": dict(**BOOK, BOOK_SAVED_SELECTION=local(-8, 2),
                      BOOK_SLOT_STATE=obj(0x32, stride=1, high=255),
                      BOOK_INVENTORY_HEAD=obj(0xc8, 4), BOOK_INVENTORY_NEXT=obj(0x2a, 4),
                      BOOK_INVENTORY_CURSOR=local(-12, 4),
                      BOOK_INVENTORY_SLOT=obj(0x3b, mode="rw", stride=1, high=255),
                      BOOK_INVENTORY_INDEX=local(-6), BOOK_INVENTORY_FOUND=local(-13)),
    "007D_0925": dict(MEMO_MEMBER=arg(10, 4), MEMO_FLAG=arg(6, 4),
                      MEMO_SCAN_INDEX=local(-3), MEMO_FALLBACK=local(-2),
                      MEMO_RESULT=local(-1, mode="w"), MEMO_COMPLETE=obj(0, mode="rw"),
                      BOOK_SLOT=BOOK_SLOT, SPELL_COLUMN=BOOK_COL),
}

# Exact local storage sizes and exported far return cleanup, from each retained
# prologue/epilogue. This table must coincide with the full 30-ID lock.
FRAME = {
    "001E_0751": (0x118, 0), "001E_0249": (0x114, 0), "001E_0928": (0x114, 0),
    "0038_19D9": (2, 10), "0038_070F": (0xc, 10), "0038_29B6": (0, 10),
    "0038_319B": (0, 10), "0038_2A11": (0, 10), "0038_29D9": (0, 10),
    "0038_2984": (0, 10), "0038_29CB": (0, 10), "0038_1671": (0, 10),
    "0038_2D88": (4, 10), "0038_2BC8": (4, 10), "0038_1399": (0x10, 10),
    "0038_0947": (2, 10), "0038_16E6": (0, 10), "0038_1AAA": (0x1c, 10),
    "009E_0E52": (8, 12), "0086_07D6": (4, 2), "0086_1040": (0xa, 0),
    "0086_302A": (0xe, 0), "0086_3058": (2, 0), "0086_2604": (0x12, 0),
    "0086_1162": (0x12, 0), "0086_1ACC": (0xc, 0),
    "006A_025C": (4, 4), "006A_090A": (0x22, 0), "006A_0B5B": (0x30, 0),
    "007D_0925": (0x12, 8),
}
