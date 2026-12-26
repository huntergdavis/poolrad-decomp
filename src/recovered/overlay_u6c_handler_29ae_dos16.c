/* OVL_006C_29AE, GAME.OVR unit 6Ch [29AEh,304Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0D68)
DOS16_CALL_FAR(0085, 0057)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_NEAR(42ED)
DOS16_CALL_FAR(00AC, 0025)
DOS16_CALL_FAR(0085, 005C)
DOS16_CALL_NEAR(4235)
DOS16_CALL_NEAR(3F31)

enum {
    /* Data-segment globals and tables. */
    DS_CLASS_MASK_TABLE = 0x05DEu,
    DS_CLASS_NAME_TABLE = 0x0D38u,
    DS_XP_TABLE_LO = 0x409Bu,
    DS_XP_TABLE_HI = 0x409Du,
    DS_FREE_TRAIN_FLAG = 0x470Cu,
    DS_GUILD_PTR = 0x49D6u,
    DS_CHAR_PTR_OFF = 0x5D92u,
    DS_CHAR_PTR_SEG = 0x5D94u,

    /* Code-segment string offsets. */
    CS_ERR_CANT_TRAIN = 0x28EEu,
    CS_ERR_NEED_GOLD = 0x290Du,
    CS_ERR_GUILD_NONE = 0x2925u,
    CS_ERR_GUILD_NEED = 0x2944u,
    CS_HDR_FORMAT = 0x295Au,
    CS_ROW_FIRST = 0x2968u,
    CS_SEP = 0x2975u,
    CS_ROW_OTHER = 0x2977u,
    CS_PROMPT_TRAIN = 0x2984u,
    CS_MSG_TRAINING = 0x299Bu,

    /* Stack frame size and negative offsets from BP. */
    FRAME_SIZE = 0x0222u,
    FRAME_CAPPED = 0x01u,
    FRAME_CAP_XP_HI = 0x03u,
    FRAME_CAP_XP_LO = 0x05u,
    FRAME_NEXT2_XP_HI = 0x07u,
    FRAME_NEXT2_XP_LO = 0x09u,
    FRAME_ELIG_MASK = 0x0Au,
    FRAME_ACTIVE_MASK = 0x0Bu,
    FRAME_TRAIN_MASK = 0x0Cu,
    FRAME_CLASS_COUNT = 0x0Du,
    FRAME_HP_ROLL = 0x0Fu,
    FRAME_DELTA = 0x11u,
    FRAME_OLD_DIFF = 0x12u,
    FRAME_CLS = 0x13u,
    FRAME_CON_BONUS = 0x15u,
    FRAME_ROW = 0x16u,
    FRAME_PREV_9B = 0x17u,
    FRAME_LVL = 0x18u,
    FRAME_PICK = 0x19u,
    FRAME_MENU_SEL = 0x1Bu,
    FRAME_FLAG_1C = 0x1Cu,
    FRAME_CHAR_SEG = 0x1Fu,
    FRAME_CHAR_OFF = 0x21u,
    FRAME_BUF_2F = 0x2Fu,
    FRAME_BUF_34 = 0x34u,
    FRAME_BUF_35 = 0x35u,
    FRAME_BUF_37 = 0x37u,
    FRAME_BUF_38 = 0x38u,
    FRAME_BUF_3C = 0x3Cu,
    FRAME_BUF_40 = 0x40u,
    FRAME_BUF_121 = 0x0121u,
    FRAME_BUF_221 = 0x0221u,

    /* Character and guild record field offsets. */
    CHAR_STAT_10 = 0x10u,
    CHAR_RACE = 0x2Eu,
    CHAR_STAT_32 = 0x32u,
    CHAR_POOL_COUNT = 0x74u,
    CHAR_POOL_SUM = 0x75u,
    CHAR_LEVELS = 0x96u,
    CHAR_FIELD_9B = 0x9Bu,
    CHAR_XP_LO = 0xACu,
    CHAR_XP_HI = 0xAEu,
    CHAR_STAT_B1 = 0xB1u,
    CHAR_TRAINED_FLAG = 0x010Cu,
    CHAR_STAT_11B = 0x011Bu,
    GUILD_MASK_OFF = 0x0550u,

    /* Miscellaneous constants. */
    TRAIN_COST = 0x03E8u,
    LAST_CLASS = 7u,
    XP_CLASS_STRIDE = 0x38u,
    CLASS_NAME_STRIDE = 0x1Bu,
    ERR_COLOR = 0x0Eu,
    CONFIRM_YES = 0x59u,
    MENU_START_ROW = 4u,
    MENU_SPECIAL_ROW = 5u
};

/* Pushes an 8-bit value in AL as a 16-bit AX argument (preserving AH). */
static void push_byte(machine *m, cpu *c, uint8_t value) {
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Pushes the far pointer ss:(bp - neg_off). */
static void push_ss_off(machine *m, cpu *c, uint16_t neg_off) {
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Pushes the far pointer cs:off. */
static void push_cs_off(machine *m, cpu *c, uint16_t off) {
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Pushes the current character far pointer from DS:5D94:5D92. */
static void push_char_ptr(machine *m, cpu *c) {
    push16(m, c, rd16(m, c->ds, DS_CHAR_PTR_SEG));
    push16(m, c, rd16(m, c->ds, DS_CHAR_PTR_OFF));
}

/* Loads the cached character far pointer from [bp - 0x21] into ES:DI. */
static void load_char_ptr(machine *m, cpu *c) {
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - FRAME_CHAR_OFF));
}

/* Loads the character's level byte for class cls into ES:DI+CHAR_LEVELS. */
static uint8_t read_class_level(machine *m, cpu *c, uint8_t cls) {
    set_al(c, cls);
    cbw(c);
    load_char_ptr(m, c);
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + CHAR_LEVELS));
}

/* Reads the class bitmask byte from DS:[0x05DE + cls]. */
static uint8_t read_class_mask(machine *m, cpu *c, uint8_t cls) {
    set_al(c, cls);
    cbw(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_CLASS_MASK_TABLE)));
    return get_al(c);
}

/* Displays a CS-string error message in color ERR_COLOR. */
static bool show_error(machine *m, cpu *c, uint16_t buf_neg, uint16_t str_off,
                       uint16_t ret_b0b, uint16_t ret_d68) {
    push_ss_off(m, c, buf_neg);
    push_cs_off(m, c, str_off);
    if (!call_0AF8_0B0B(m, c, ret_b0b)) {
        return false;
    }
    push_byte(m, c, ERR_COLOR);
    return call_0709_0D68(m, c, ret_d68);
}

/* Computes the XP table offset for ([bp - 0x18] + add_levels, [bp - 0x13]) in DI. */
static void class_xp_ptr(machine *m, cpu *c, uint8_t add_levels) {
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LVL)));
    for (uint8_t k = 0; k < add_levels; k++) {
        set_al(c, inc8(c, get_al(c)));
    }
    cbw(c);
    c->ax = shl16(c, c->ax, 1u);
    c->ax = shl16(c, c->ax, 1u);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS)));
    cbw(c);
    c->dx = XP_CLASS_STRIDE;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
}

/* Returns true if the current race/class/level/stat hits the level cap (2A75h..2B85h). */
static bool is_class_capped(machine *m, cpu *c) {
    uint8_t cls = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS));
    uint8_t lvl = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LVL));
    load_char_ptr(m, c);
    uint8_t race = rd8(m, c->es, (uint16_t)(c->di + CHAR_RACE));
    set_al(c, race);

    cmp8(c, race, 1u);
    if (race == 1u) {
        cmp8(c, cls, 2u);
        if (cls == 2u) {
            cmp8(c, lvl, 8u);
            if (lvl == 8u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat == 0x11u) {
                    return true;
                }
            }
            cmp8(c, lvl, 7u);
            if (lvl == 7u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat < 0x11u) {
                    return true;
                }
            }
        }
        return false;
    }

    cmp8(c, race, 2u);
    if (race == 2u) {
        cmp8(c, cls, 2u);
        if (cls == 2u) {
            cmp8(c, lvl, 7u);
            if (lvl == 7u) {
                return true;
            }
            cmp8(c, lvl, 6u);
            if (lvl == 6u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat == 0x11u) {
                    return true;
                }
            }
            cmp8(c, lvl, 5u);
            if (lvl == 5u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat < 0x11u) {
                    return true;
                }
            }
        }
        return false;
    }

    cmp8(c, race, 3u);
    if (race == 3u) {
        cmp8(c, cls, 2u);
        if (cls == 2u) {
            cmp8(c, lvl, 6u);
            if (lvl == 6u) {
                return true;
            }
            cmp8(c, lvl, 5u);
            if (lvl == 5u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x12u);
                if (stat < 0x12u) {
                    return true;
                }
            }
        }
        return false;
    }

    cmp8(c, race, 4u);
    if (race == 4u) {
        cmp8(c, cls, 0u);
        if (cls == 0u) {
            cmp8(c, lvl, 5u);
            return lvl == 5u;
        }
        cmp8(c, cls, 2u);
        if (cls == 2u) {
            cmp8(c, lvl, 8u);
            if (lvl == 8u) {
                return true;
            }
            cmp8(c, lvl, 7u);
            if (lvl == 7u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat == 0x11u) {
                    return true;
                }
            }
            cmp8(c, lvl, 6u);
            if (lvl == 6u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat < 0x11u) {
                    return true;
                }
            }
        }
        return false;
    }

    cmp8(c, race, 5u);
    if (race == 5u) {
        cmp8(c, cls, 2u);
        if (cls == 2u) {
            cmp8(c, lvl, 6u);
            if (lvl == 6u) {
                return true;
            }
            cmp8(c, lvl, 5u);
            if (lvl == 5u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat == 0x11u) {
                    return true;
                }
            }
            cmp8(c, lvl, 4u);
            if (lvl == 4u) {
                load_char_ptr(m, c);
                uint8_t stat = rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_10));
                cmp8(c, stat, 0x11u);
                if (stat < 0x11u) {
                    return true;
                }
            }
        }
    }
    return false;
}

/* Prints one eligible class row ("<level+1> <class name>") at [bp - 0x16]. */
static bool print_eligible_class(machine *m, cpu *c, uint16_t str_off,
                                 uint16_t r_b0b, uint16_t r_1037,
                                 uint16_t r_b98a, uint16_t r_b98b,
                                 uint16_t r_b98c, uint16_t r_626) {
    push_byte(m, c, 6u);
    push_byte(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)));
    push_byte(m, c, 0x0Au);
    push_ss_off(m, c, FRAME_BUF_221);
    push_cs_off(m, c, str_off);
    if (!call_0AF8_0B0B(m, c, r_b0b)) {
        return false;
    }
    push_ss_off(m, c, FRAME_BUF_121);
    set_al(c, read_class_level(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS))));
    cbw(c);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    if (!call_00BA_1037(m, c, r_1037)) {
        return false;
    }
    if (!call_0AF8_0B98(m, c, r_b98a)) {
        return false;
    }
    push_cs_off(m, c, CS_SEP);
    if (!call_0AF8_0B98(m, c, r_b98b)) {
        return false;
    }
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS)));
    cbw(c);
    c->dx = CLASS_NAME_STRIDE;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, DS_CLASS_NAME_TABLE);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, r_b98c)) {
        return false;
    }
    return call_0709_0626(m, c, r_626);
}

/* Compares two 32-bit pairs (signed high word, unsigned low word): a > b. */
static bool cmp_i32_gt_unsigned_lo(cpu *c, uint16_t lo_a, uint16_t hi_a,
                                   uint16_t lo_b, uint16_t hi_b) {
    cmp16(c, hi_a, hi_b);
    if ((int16_t)hi_a < (int16_t)hi_b) {
        return false;
    }
    if ((int16_t)hi_a > (int16_t)hi_b) {
        return true;
    }
    cmp16(c, lo_a, lo_b);
    return lo_a > lo_b;
}

/* Compares two 32-bit pairs (signed high word, unsigned low word): a >= b. */
static bool cmp_i32_ge_unsigned_lo(cpu *c, uint16_t lo_a, uint16_t hi_a,
                                   uint16_t lo_b, uint16_t hi_b) {
    cmp16(c, hi_a, hi_b);
    if ((int16_t)hi_a < (int16_t)hi_b) {
        return false;
    }
    if ((int16_t)hi_a > (int16_t)hi_b) {
        return true;
    }
    cmp16(c, lo_a, lo_b);
    return lo_a >= lo_b;
}

/* Compares two 32-bit pairs (signed high word, unsigned low word): a < b. */
static bool cmp_i32_lt_unsigned_lo(cpu *c, uint16_t lo_a, uint16_t hi_a,
                                   uint16_t lo_b, uint16_t hi_b) {
    cmp16(c, hi_a, hi_b);
    if ((int16_t)hi_a < (int16_t)hi_b) {
        return true;
    }
    if ((int16_t)hi_a > (int16_t)hi_b) {
        return false;
    }
    cmp16(c, lo_a, lo_b);
    return lo_a < lo_b;
}

/* ANDs the mask byte at [bp - neg_off] with the guild mask word at [guild + 0x0550]. */
static uint16_t guild_mask_and(machine *m, cpu *c, uint16_t neg_off) {
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - neg_off)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_GUILD_PTR);
    return and16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + GUILD_MASK_OFF)));
}

/* Body of OVL_006C_29AE; returns false if any outside call is refused. */
static bool ovl_006c_29ae_body(machine *m, cpu *c) {
    c->di = les(m, c, c->ds, DS_CHAR_PTR_OFF);
    {
        uint8_t trained = rd8(m, c->es, (uint16_t)(c->di + CHAR_TRAINED_FLAG));
        cmp8(c, trained, 0u);
        if (trained != 0u) {
            uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
            cmp8(c, free_flag, 0u);
            if (free_flag == 0u) {
                return show_error(m, c, FRAME_BUF_3C, CS_ERR_CANT_TRAIN, 0x29D7u, 0x29DFu);
            }
        }
    }

    push_char_ptr(m, c);
    if (!call_0085_0057(m, c, 0x29EFu)) {
        return false;
    }
    if (cmp_i32_lt_unsigned_lo(c, c->ax, c->dx, TRAIN_COST, 0u)) {
        uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
        cmp8(c, free_flag, 0u);
        if (free_flag == 0u) {
            return show_error(m, c, FRAME_BUF_35, CS_ERR_NEED_GOLD, 0x2A11u, 0x2A19u);
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ELIG_MASK), 0u);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ACTIVE_MASK), 0u);
    c->di = les(m, c, c->ds, DS_CHAR_PTR_OFF);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CHAR_OFF), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CHAR_SEG), c->es);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_LO), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_HI), c->ax);

    /* Pass 1: compute active/eligible class bitmasks and XP cap (2A36h..2C85h). */
    for (uint8_t cls = 0;; cls++) {
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS), cls);
        int8_t lvl_check = (int8_t)read_class_level(m, c, cls);
        cmp8(c, (uint8_t)lvl_check, 0u);
        if (lvl_check > 0) {
            uint8_t mask = read_class_mask(m, c, cls);
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ACTIVE_MASK),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ACTIVE_MASK)), mask));
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAPPED), 0u);
            set_al(c, read_class_level(m, c, cls));
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_LVL), get_al(c));

            if (is_class_capped(m, c)) {
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAPPED), 1u);
            }
            uint8_t capped = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CAPPED));
            cmp8(c, capped, 0u);
            if (capped == 0u) {
                class_xp_ptr(m, c, 1u);
                c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_LO));
                c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_HI));
                load_char_ptr(m, c);
                bool need_more = cmp_i32_gt_unsigned_lo(
                    c, c->ax, c->dx,
                    rd16(m, c->es, (uint16_t)(c->di + CHAR_XP_LO)),
                    rd16(m, c->es, (uint16_t)(c->di + CHAR_XP_HI)));
                bool ok = !need_more;
                if (need_more) {
                    uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
                    cmp8(c, free_flag, 0u);
                    ok = (free_flag != 0u);
                }
                if (ok) {
                    class_xp_ptr(m, c, 1u);
                    uint16_t xp_hi = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_HI));
                    uint16_t xp_lo = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_LO));
                    if (cmp_i32_gt_unsigned_lo(c, xp_lo, xp_hi, 0u, 0u)) {
                        uint8_t elig_mask = read_class_mask(m, c, cls);
                        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ELIG_MASK),
                            add8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ELIG_MASK)), elig_mask));
                        class_xp_ptr(m, c, 2u);
                        c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_LO));
                        c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_XP_TABLE_HI));
                        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_LO), c->ax);
                        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_HI), c->dx);
                        if (cmp_i32_gt_unsigned_lo(
                                c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_LO)),
                                rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_HI)), 0u, 0u)) {
                            load_char_ptr(m, c);
                            c->ax = rd16(m, c->es, (uint16_t)(c->di + CHAR_XP_LO));
                            c->dx = rd16(m, c->es, (uint16_t)(c->di + CHAR_XP_HI));
                            if (cmp_i32_ge_unsigned_lo(
                                    c, c->ax, c->dx,
                                    rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_LO)),
                                    rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_HI)))) {
                                c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_LO));
                                c->dx = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_HI));
                                if (cmp_i32_gt_unsigned_lo(
                                        c, c->ax, c->dx,
                                        rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_LO)),
                                        rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_HI)))) {
                                    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_LO));
                                    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEXT2_XP_HI));
                                    c->ax = sub16(c, c->ax, 1u);
                                    c->dx = sbb16(c, c->dx, 0u);
                                    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_LO), c->ax);
                                    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_HI), c->dx);
                                }
                            }
                        }
                    }
                }
            }
        }
        cmp8(c, cls, LAST_CLASS);
        if (cls == LAST_CLASS) {
            break;
        }
    }

    if (cmp_i32_gt_unsigned_lo(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_LO)),
                               rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_HI)), 0u, 0u)) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_LO));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CAP_XP_HI));
        load_char_ptr(m, c);
        wr16(m, c->es, (uint16_t)(c->di + CHAR_XP_LO), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + CHAR_XP_HI), c->dx);
    }

    {
        uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
        cmp8(c, free_flag, 0u);
        if (free_flag == 0u) {
            c->ax = guild_mask_and(m, c, FRAME_ACTIVE_MASK);
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) == 0u) {
                return show_error(m, c, FRAME_BUF_40, CS_ERR_GUILD_NONE, 0x2CCFu, 0x2CD7u);
            }
            c->ax = guild_mask_and(m, c, FRAME_ELIG_MASK);
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) == 0u) {
                return show_error(m, c, FRAME_BUF_37, CS_ERR_GUILD_NEED, 0x2CFDu, 0x2D05u);
            }
        }
    }

    {
        uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
        cmp8(c, free_flag, 0u);
        if (free_flag == 0u) {
            c->ax = guild_mask_and(m, c, FRAME_ELIG_MASK);
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_TRAIN_MASK), get_al(c));
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ELIG_MASK)));
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_TRAIN_MASK), get_al(c));
        }
    }

    push_byte(m, c, 1u);
    push_byte(m, c, 1u);
    push_byte(m, c, 0x26u);
    push_byte(m, c, 0x16u);
    if (!call_03F1_0137(m, c, 0x2D39u)) {
        return false;
    }

    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW), MENU_START_ROW);
    push_char_ptr(m, c);
    push_byte(m, c, 4u);
    push_byte(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)));
    push_byte(m, c, 0u);
    if (!call_00BA_1816(m, c, 0x2D54u)) {
        return false;
    }

    load_char_ptr(m, c);
    set_al(c, rd8(m, c->es, c->di));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 4u);
    push16(m, c, c->ax);
    push_byte(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)));
    push_byte(m, c, 0x0Au);
    push_ss_off(m, c, FRAME_BUF_2F);
    push_cs_off(m, c, CS_HDR_FORMAT);
    if (!call_0AF8_0B0B(m, c, 0x2D76u)) {
        return false;
    }
    if (!call_0709_0626(m, c, 0x2D7Bu)) {
        return false;
    }

    /* Pass 2: list eligible classes to be trained (2D7Bh..2E7Fh). */
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS), 0u);
    for (;;) {
        uint8_t cls = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS));
        int8_t lvl_check = (int8_t)read_class_level(m, c, cls);
        cmp8(c, (uint8_t)lvl_check, 0u);
        if (lvl_check > 0) {
            set_al(c, read_class_mask(m, c, cls));
            set_al(c, and8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp - FRAME_TRAIN_MASK))));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) > 0u) {
                uint8_t row = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)));
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_ROW), row);
                cmp8(c, row, MENU_SPECIAL_ROW);
                if (row == MENU_SPECIAL_ROW) {
                    if (!print_eligible_class(m, c, CS_ROW_FIRST, 0x2DCFu, 0x2DEBu,
                                              0x2DF0u, 0x2DFAu, 0x2E10u, 0x2E15u)) {
                        return false;
                    }
                } else {
                    if (!print_eligible_class(m, c, CS_ROW_OTHER, 0x2E31u, 0x2E4Du,
                                              0x2E52u, 0x2E5Cu, 0x2E72u, 0x2E77u)) {
                        return false;
                    }
                }
            }
        }
        cls = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS));
        cmp8(c, cls, LAST_CLASS);
        if (cls == LAST_CLASS) {
            break;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS), inc8(c, cls));
    }

    push_ss_off(m, c, FRAME_BUF_38);
    push_cs_off(m, c, CS_PROMPT_TRAIN);
    if (!call_0AF8_0B0B(m, c, 0x2E8Fu)) {
        return false;
    }
    push_byte(m, c, 0x0Du);
    push_byte(m, c, 0x0Au);
    push_byte(m, c, 0x0Fu);
    if (!call_03C5_0039(m, c, 0x2E9Du)) {
        return false;
    }
    {
        uint8_t answer = get_al(c);
        cmp8(c, answer, CONFIRM_YES);
        if (answer != CONFIRM_YES) {
            return true;
        }
    }

    push_ss_off(m, c, FRAME_BUF_34);
    push_cs_off(m, c, CS_MSG_TRAINING);
    if (!call_0AF8_0B0B(m, c, 0x2EB3u)) {
        return false;
    }
    if (!call_00BA_1693(m, c, 0x2EB8u)) {
        return false;
    }

    {
        uint8_t free_flag = rd8(m, c->ds, DS_FREE_TRAIN_FLAG);
        cmp8(c, free_flag, 0u);
        if (free_flag == 0u) {
            c->ax = TRAIN_COST;
            c->dx = xor16(c, c->dx, c->dx);
            push16(m, c, c->dx);
            push16(m, c, c->ax);
            push_char_ptr(m, c);
            if (!call_near_42ED(m, c, 0x2ED2u)) {
                return false;
            }
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLASS_COUNT), 0u);
    load_char_ptr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_FIELD_9B)));
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_PREV_9B), get_al(c));

    /* Pass 3: increment eligible class levels and adjust pool (2EE1h..2F51h). */
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS), 0u);
    for (;;) {
        uint8_t cls = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS));
        int8_t lvl_check = (int8_t)read_class_level(m, c, cls);
        cmp8(c, (uint8_t)lvl_check, 0u);
        if (lvl_check > 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLASS_COUNT),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLASS_COUNT))));
            set_al(c, read_class_mask(m, c, cls));
            set_al(c, and8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp - FRAME_TRAIN_MASK))));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) > 0u) {
                set_al(c, cls);
                cbw(c);
                load_char_ptr(m, c);
                c->di = add16(c, c->di, c->ax);
                wr8(m, c->es, (uint16_t)(c->di + CHAR_LEVELS),
                    inc8(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_LEVELS))));
                load_char_ptr(m, c);
                uint8_t pool_cnt = rd8(m, c->es, (uint16_t)(c->di + CHAR_POOL_COUNT));
                cmp8(c, pool_cnt, 0u);
                if (pool_cnt > 0u) {
                    load_char_ptr(m, c);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_POOL_COUNT)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->cx = c->ax;
                    load_char_ptr(m, c);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_POOL_SUM)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    cwd(c);
                    idiv16(c, c->cx);
                    load_char_ptr(m, c);
                    wr8(m, c->es, (uint16_t)(c->di + CHAR_POOL_SUM),
                        sub8(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_POOL_SUM)), get_al(c)));
                    load_char_ptr(m, c);
                    wr8(m, c->es, (uint16_t)(c->di + CHAR_POOL_COUNT),
                        dec8(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_POOL_COUNT))));
                }
            }
        }
        /* Re-read [bp - 0x13] after pointer writes to [char + cls + 0x96], +0x75, +0x74 (2F4Ch). */
        cls = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS));
        cmp8(c, cls, LAST_CLASS);
        if (cls == LAST_CLASS) {
            break;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CLS), inc8(c, cls));
    }

    push_char_ptr(m, c);
    if (!call_00AC_0025(m, c, 0x2F5Fu)) {
        return false;
    }

    load_char_ptr(m, c);
    {
        uint8_t new_9b = rd8(m, c->es, (uint16_t)(c->di + CHAR_FIELD_9B));
        set_al(c, new_9b);
        uint8_t old_9b = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_PREV_9B));
        cmp8(c, new_9b, old_9b);
        if ((int8_t)new_9b > (int8_t)old_9b) {
            wr16(m, c->ss, (uint16_t)(c->bp - FRAME_MENU_SEL), 0xFFFFu);
            for (;;) {
                push_byte(m, c, 4u);
                push_byte(m, c, 4u);
                push_ss_off(m, c, FRAME_MENU_SEL);
                push_ss_off(m, c, FRAME_FLAG_1C);
                if (!call_0085_005C(m, c, 0x2F86u)) {
                    return false;
                }
                uint8_t picked = get_al(c);
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_PICK), picked);
                cmp8(c, picked, 0u);
                if (picked > 0u) {
                    break;
                }
                uint8_t cont = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_FLAG_1C));
                cmp8(c, cont, 0u);
                if (cont == 0u) {
                    break;
                }
            }
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_PICK)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            load_char_ptr(m, c);
            c->di = add16(c, c->di, c->ax);
            wr8(m, c->es, (uint16_t)(c->di + CHAR_STAT_32), 1u);
        }
    }

    push_char_ptr(m, c);
    push_byte(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_TRAIN_MASK)));
    if (!call_near_4235(m, c, 0x2FB4u)) {
        return false;
    }
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_HP_ROLL), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLASS_COUNT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_HP_ROLL));
    cwd(c);
    idiv16(c, c->cx);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA), c->ax);
    cmp16(c, c->ax, 0u);
    if (c->ax == 0u) {
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA), 1u);
    }
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA)));
    load_char_ptr(m, c);
    wr8(m, c->es, (uint16_t)(c->di + CHAR_STAT_B1),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_B1)), get_al(c)));

    push_char_ptr(m, c);
    if (!call_near_3F31(m, c, 0x2FEBu)) {
        return false;
    }
    cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_CON_BONUS), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CLASS_COUNT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_HP_ROLL));
    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_CON_BONUS)));
    cwd(c);
    idiv16(c, c->cx);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA), c->ax);
    cmp16(c, c->ax, 1u);
    if ((int16_t)c->ax < 1) {
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA), 1u);
    }

    load_char_ptr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    load_char_ptr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_32)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_OLD_DIFF), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_DELTA)));
    load_char_ptr(m, c);
    wr8(m, c->es, (uint16_t)(c->di + CHAR_STAT_32),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_32)), get_al(c)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_OLD_DIFF)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    load_char_ptr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + CHAR_STAT_32)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    load_char_ptr(m, c);
    wr8(m, c->es, (uint16_t)(c->di + CHAR_STAT_11B), get_al(c));
    return true;
}

static void ovl_006c_29ae(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);

    if (!ovl_006c_29ae_body(m, c)) {
        return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_ovl_006c_29ae, 0x29AEu, ovl_006c_29ae)
