# DECISIONS.md — Translation Decision Registry

Single Source of Truth for all cross-issue Chinese translation naming decisions.
Before translating any entity name, check this file for existing rulings.

**Maintenance rule**: Decision execution status is updated by the commit that fixes
the affected file. Each commit body annotates `Updates: DECISION-XXX` when it
resolves an outstanding ❌. Decisions with deferred asset changes must also
record line landing by terminology group: cite the actual asset commit/merged PR
for each line, or give the remaining location or a reason it is not applicable.

**Status values**:
- `active` — Currently in effect
- `superseded` → points to replacement decision ID
- `reversed` — Explicitly abandoned (e.g., English source misunderstood)

Agent memory is not authoritative. Resolve current context from this file and
`docs/glossary.md` in the active worktree.

---

## Type-A: Entity Rulings (god/monster/spell/item names)

---

### D-A-001 — Sif Muna → 西芙·穆娜

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-26
- **Source**: [legacy issue 2 `TODO_GODNAME.md`][legacy-2-godname]
- **Choice**: 西芙·穆娜
- **Rejected**: 席夫·穆纳
- **Rationale**: `芙` (lotus) is common in goddess names, better matches the Norse goddess gender than `夫` (man/husband)
- **Affected files**:
  - `dat/database/zh/godname.txt` ✅
  - `dat/descript/zh/gods.txt` (×4) ✅
  - `dat/database/zh/godspeak.txt` (×2) ✅
  - `dat/database/zh/FAQ.txt` ✅
  - `dat/descript/zh/features.txt` ✅
- **Tracking issue**: [legacy issue 13][legacy-13]
- **Resolved**: 2026-06-27 (legacy issue 13 + follow-up)

---

### D-A-002 — Trog → 特洛格

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-26
- **Source**: [legacy issue 2 `TODO_GODNAME.md`][legacy-2-godname]
- **Choice**: 特洛格
- **Rejected**: 特洛戈
- **Rationale**: `格` matches the hard 'g' ending better; `戈` (dagger-axe) reads as an ancient weapon rather than a name syllable
- **Affected files**:
  - `dat/database/zh/godname.txt` ✅
  - `dat/descript/zh/egos.txt` ✅
  - `dat/descript/zh/hints.txt` ✅
  - `dat/descript/zh/spells.txt` ✅
  - `dat/descript/zh/status.txt` ✅
  - `dat/descript/zh/gods.txt` (×10) ✅
  - `dat/database/zh/godspeak.txt` (×2) ✅
  - `dat/database/zh/FAQ.txt` ✅
  - `dat/database/zh/help.txt` ✅
  - `dat/descript/zh/unrand.txt` (×2) ✅
  - `dat/descript/zh/backgrounds.txt` ✅
  - `dat/descript/zh/features.txt` ✅
  - `dat/descript/zh/tutorial.txt` (×2) ✅
  - `dat/descript/zh/ability.txt` ✅
- **Tracking issue**: [legacy issue 13][legacy-13]
- **Resolved**: 2026-06-27 (legacy issue 13 + follow-up)

---

### D-A-003 — Kikubaaqudgha → 奇库巴库哈

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 13][legacy-13]
- **Choice**: 奇库巴库哈
- **Rejected**: 奇库巴库加
- **Rationale**: `哈` preserves the breathy 'gha' ending; `加` (add/plus) was a phonetic mismatch
- **Affected files**:
  - `dat/database/zh/godspeak.txt` ✅
  - `dat/descript/zh/gods.txt` ✅
  - `dat/descript/zh/ability.txt` ✅
  - `dat/descript/zh/features.txt` ✅
  - `dat/descript/zh/items.txt` ✅
  - `dat/descript/zh/monsters.txt` ✅
  - `dat/database/zh/graffiti.txt` ✅ (created with correct name in Phase 1)
- **Tracking issue**: [legacy issue 13][legacy-13]

---

### D-A-004 — Nemelex Xobeh middle dot → U+00B7

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 12][legacy-12] Phase 0
- **Choice**: U+00B7 (·) as separator in 尼姆雷斯·索布
- **Rejected**: U+30FB (・) katakana middle dot
- **Rationale**: U+00B7 is the standard Chinese middle dot; U+30FB is CJK-specific and renders inconsistently across fonts
- **Affected files**:
  - `dat/database/zh/godname.txt` ✅
  - All other references use U+00B7 ✅
- **Tracking issue**: [legacy issue 12][legacy-12]

---

### D-A-005 — Vehumet → 维胡梅特

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 12][legacy-12] Phase 0
- **Choice**: 维胡梅特
- **Rejected**: (none — this was the original translation, confirmed correct)
- **Rationale**: Phonetic transliteration is accurate and already in use across all files
- **Affected files**: All files use 维胡梅特 ✅
- **Tracking issue**: [legacy issue 12][legacy-12]

---

### D-A-006 — The Shining One → 光辉者

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 12][legacy-12] Phase 0
- **Choice**: 光辉者
- **Rejected**: (none — confirmed correct)
- **Rationale**: Semantic translation; `光辉` (radiance/glory) + `者` (-er suffix) matches the god title pattern
- **Affected files**: All files use 光辉者 ✅
- **Tracking issue**: [legacy issue 12][legacy-12]

---

### D-A-007 — draconian → 龙人

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 龙人
- **Rejected**: `It inflicts extra damage against dragons and draconians. → 龙裔`
  (over-specifies bloodline)
- **Rationale**: 龙人 captures the half-dragon, half-humanoid nature. Color prefixes follow simple modifier pattern (黑龙人, 绿龙人). Standard convention for dragonborn-style races in Chinese fantasy.
- **Examples**: black draconian → 黑龙人, draconian annihilator → 龙人湮灭者, draconian stormcaller → 龙人风暴召唤者

| Context | ZH |
|---|---|
| `It inflicts extra damage against dragons and draconians.` | 对龙和龙人造成额外伤害。 |

---

### D-A-008 — deep elf → 精灵

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 精灵 (不加"深"前缀)
- **Rejected**: 深精灵 (not adopted for the compact display name; this deliberately omits the spatial qualifier, not because 精灵 inherently means subterranean elf)
- **Rationale**: DCSS has no generic "elf" monster — only "deep elf X" subtypes, so "精灵" unambiguously means "deep elf" in monster context. Player species "High Elf → 高等精灵" also uses 精灵, mirroring the English relationship. The "deep" spatial connotation is sacrificed for natural Chinese readability.
- **Examples**: deep elf annihilator → 精灵湮灭者, deep elf blademaster → 精灵剑圣, deep elf high priest → 精灵大祭司

---

### D-A-009 — orc → 兽人

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 兽人
- **Rejected**: 半兽人 (orcs are a distinct race, not half-human)
- **Rationale**: Standard convention from Warcraft/LoTR translations. All entries consistent.
- **Examples**: orc knight → 兽人骑士, orc warlord → 兽人军阀, orc apostle → 兽人使徒
- **Resolved issue**: `orc wizard → 兽人巫师` and
  `orc sorcerer → 兽人术士` are now distinct; see D-A-041.

---

### D-A-010 — merfolk → 人鱼

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 人鱼
- **Rejected**: 鱼人（与现行名称、术语表及人鱼职业系列不一致）
- **Rationale**: 人鱼是现行 `source.txt` 与术语表采用的族名；职业和
  特殊个体均以前缀方式继承，避免名称与描述消费者分裂。
- **Examples**: merfolk aquamancer → 人鱼水法师, merfolk impaler → 人鱼穿刺者, merfolk siren → 人鱼塞壬

---

### D-A-011 — spriggan → 小精灵

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 小精灵
- **Rejected**: 树精 (too plant-specific), 妖精 (too generic)
- **Rationale**: 小精灵 captures the small, fairy-like nature. Differentiated from 精灵 (deep elf) by the diminutive 小. In gameplay these two creature types never appear in similar contexts, so the partial term overlap is not a practical issue.
- **Examples**: spriggan air mage → 小精灵气法师, spriggan berserker → 小精灵狂战士, spriggan rider → 小精灵骑手

---

### D-A-012 — naga → 纳迦

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 纳迦
- **Rejected**: 蛇人 (loses mythological specificity), 娜迦 (娜 is feminine — naga are gender-neutral)
- **Rationale**: 纳迦 is the standard Chinese transliteration from Hindu/Buddhist mythology. Consistent across all entries including nagaraja → 纳迦王.
- **Examples**: naga mage → 纳迦法师, naga sharpshooter → 纳迦神射手, nagaraja → 纳迦王

---

### D-A-013 — demonspawn → 恶魔裔

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 恶魔裔
- **Rejected**: 魔裔 (ambiguous — could mean 魔鬼后裔), 恶魔后裔 (too long)
- **Rationale**: 裔 suffix precisely denotes bloodline/lineage, matching -spawn semantics.
- **Examples**: demonspawn blood saint → 恶魔裔血圣, demonspawn corrupter → 恶魔裔腐蚀者, demonspawn warmonger → 恶魔裔战争贩子

---

### D-A-014 — tengu → 天狗

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 天狗
- **Rejected**: 天狗人 (unnecessary), 鸟人 (derogatory)
- **Rationale**: 天狗 is the direct Chinese term for tengu — a well-known yokai in East Asian folklore. No qualifiers needed.
- **Examples**: tengu conjurer → 天狗咒法师, tengu reaver → 天狗掠夺者, tengu warrior → 天狗战士

---

### D-A-015 — dragon → 龙

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 龙 (element/type prefix: X龙)
- **Rejected**: (none — 龙 is the only viable option)
- **Rationale**: Universal Chinese term. Element/modifier precedes: 酸龙, 骨龙, 火龙, 金龙, 冰龙, 铁龙. Special: komodo dragon → 科摩多龙 (transliteration, not 巨蜥).
- **Examples**: acid dragon → 酸龙, golden dragon → 金龙, storm dragon → 风暴龙
- **See also**: D-A-016 (drake → 幼龙)

---

### D-A-016 — drake → 幼龙

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 幼龙
- **Rejected**: 小龙 (too informal/ambiguous — "Summon Drakes" previously used 召唤小龙 and is now unified to 幼龙), 龙兽 (reads as "dragon-beast"), 雏龙 (avian, hatchling-specific)
- **Rationale**: 幼龙 distinguishes smaller/younger drakes from adult dragons (龙). This is the key structural distinction: the Chinese dragon taxonomy uses 幼龙 vs 龙. **Pre-existing inconsistency fixed**: "Summon Drakes" changed from 召唤小龙 to 召唤幼龙.
- **Examples**: drake → 幼龙, rime drake → 霜幼龙, death drake → 死亡幼龙, wind drake → 风幼龙

---

### D-A-017 — imp → 小恶魔

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 小恶魔
- **Rejected**: 小鬼 (too folkloric/goblin), 魔童 (implies child-demon, not low-rank)
- **Rationale**: 小 captures both diminutive size and low-tier rank. 恶魔 establishes demonic nature. Color/modifier precedes the full compound: 蔚蓝小恶魔, 暗影小恶魔.
- **Examples**: crimson imp → 深红小恶魔, shadow imp → 暗影小恶魔, white imp → 白色小恶魔

---

### D-A-018 — golem → 魔像

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 魔像
- **Rejected**: 石魔像 (too specific), 构造体 (too sci-fi), 魔偶 (too puppet-like)
- **Rationale**: 魔像 is the established RPG convention (Diablo, Warcraft). Works for all materials.
- **Examples**: golem → 魔像, iron golem → 铁魔像, toenail golem → 趾甲魔像

---

### D-A-019 — lich → 巫妖

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 巫妖
- **Rejected**: 亡灵巫师 (loses the specific lich concept), 尸巫 (too narrow)
- **Rationale**: Standard D&D/Warcraft convention. 巫 (sorcery) + 妖 (unnatural being).
- **Examples**: lich → 巫妖, ancient lich → 远古巫妖, dread lich → 恐怖巫妖

---

### D-A-020 — horror → 恐怖

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 恐怖 (modifier + 恐怖 for subtypes)
- **Rejected**: 惊骇体 (unnecessary 体 suffix), 梦魇 (too dream/nightmare-specific)
- **Rationale**: 恐怖 is treated as a monster type like 元素. Modifier precedes: 潜伏恐怖, 无形恐怖. Though 恐怖 is adjective-primary in Chinese, DCSS horrors always appear with a prefix qualifier, so standalone usage is essentially theoretical. The compounds read naturally as "[qualifier] + horror-type".
- **Examples**: lurking horror → 潜伏恐怖, unseen horror → 无形恐怖, thrashing horror → 鞭笞恐怖

---

### D-A-021 — elemental → 元素

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 元素 (element type prefix: X元素)
- **Rejected**: 元素体 (unnecessary 体), 精灵 (collision with elf)
- **Rationale**: Standard term. Element type prefixed: 气元素, 地元素, 火元素.
- **Examples**: air elemental → 气元素, fire elemental → 火元素, quicksilver elemental → 水银元素

---

### D-A-022 — ironbound → 铁缚

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 铁缚 (prefix, followed by class name)
- **Rejected**: 铁链 (too literal chains), 缚铁 (verb-object, unusual as modifier), 铁枷 (punishment device)
- **Rationale**: 铁缚 captures "bound/encased in iron." The 缚 evokes the dwarven ironforge aesthetic with grimdark undertones.
- **Examples**: ironbound beastmaster → 铁缚驯兽师, ironbound thunderhulk → 铁缚雷躯, ironbound frostheart → 铁缚霜心

---

### D-A-023 — death (prefix) → 死亡

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 死亡
- **Rejected**: 死 (too short, parsing ambiguity), 亡 (too literary, ambiguous standalone)
- **Rationale**: 死亡 is the standard undead-monster prefix. Note: standalone "death" as a spell school is translated differently (亡语), but in monster name prefixes, always use 死亡.
- **Examples**: death cob → 死亡玉米棒, death knight → 死亡骑士, deathcap → 死亡菌

---

### D-A-024 — hell (prefix) → 地狱

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 地狱
- **Rejected**: 炼狱 (purgatory — different concept), 魔 (too broad)
- **Rationale**: 地狱 maps directly to Hell as location/domain. Used as prefix for Hells-branch monsters. Differentiated from 恶魔 (demon race) and 亡灵 (undead).
- **Examples**: hell hound → 地狱犬, hell knight → 地狱骑士, hell lord → 地狱领主

---

### D-A-025 — iron (prefix) → 铁

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 铁 (single character prefix)
- **Rejected**: 钢铁 (too modern/industrial)
- **Rationale**: Standard elemental prefix across all monster types: 铁龙, 铁魔像, 铁元素, 铁巨人, 铁小恶魔, 铁巨魔. Single-character integrates cleanly with all roots.
- **Examples**: iron dragon → 铁龙, iron elemental → 铁元素, iron troll → 铁巨魔

---

### D-A-026 — sensed monster → 感知到的怪物

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05; semantic correction 2026-11-02
- **Source**: Monster name terminology batch; full six-name dependency re-review
- **Choice**: Base `sensed monster → 感知到的怪物`; subtypes `trivial → 感知到的微不足道的怪物`, `easy → 感知到的弱小怪物`, `tough → 感知到的危险怪物`, `nasty → 感知到的极危险怪物`, `friendly → 感知到的友方怪物`.
- **Rejected**: 侦测怪物 (too military/radar), 灵知怪物 (too esoteric). The former subtype labels 简单感知怪物／困难感知怪物 confuse threat with the difficulty of detection; 微弱感知怪物 can imply a weak signal, while 危险感知怪物 alone loses the stronger nasty tier.
- **Rationale**: These are detected-monster display placeholders. `god-passive.cc:ash_monster_tier` selects the four hostile tiers from `monster_info::threat`; `mutation.cc:check_monster_detect` distinguishes friendly, tiered and generic detected monsters. `dat/descript/monsters.txt` defines the tier descriptions as trivially weak, weak, somewhat dangerous and very dangerous. The Chinese names now qualify the monster with that threat level and retain the detected state; they do not describe detection difficulty. The existing six Chinese description bodies already preserve those meanings and remain unchanged.
- **Scope**: Six display names only. English monster names, YAML identities, enum ordering, threat calculation and friendly detection are unchanged. The 2026-11-02 correction replaces the old subtype examples, not the term 感知 or the underlying mechanics.

---

### D-A-027 — ogre → 食人魔

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 食人魔
- **Rejected**: 巨人 (collision with giant), 巨怪 (too close to troll)
- **Rationale**: Standard Warcraft/D&D convention. Distinct from 巨魔 (troll) and 巨人 (giant). Modifier-before-root: 双头食人魔.
- **Examples**: ogre → 食人魔, ogre mage → 食人魔法师, two-headed ogre → 双头食人魔

---

### D-A-028 — troll → 巨魔

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Monster name terminology batch
- **Choice**: 巨魔
- **Rejected**: 穴居巨魔 (unnecessary regional specificity)
- **Rationale**: Standard Warcraft convention. Consistent subtypes: 铁巨魔, 月巨魔. "Deep troll" → 深渊巨魔 uses 深渊 rather than 深 because 深渊巨魔 is an established convention for abyssal trolls in Chinese fantasy.
- **Examples**: troll → 巨魔, iron troll → 铁巨魔, moon troll → 月巨魔, deep troll → 深渊巨魔

---

### D-A-029 — jelly → 果冻怪

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Terminology consistency audit
- **Choice**: 果冻怪 (azure jelly→天蓝果冻怪, star jelly→星之果冻, Royal Jelly→果冻王)
- **Rejected**: 史莱姆 (collision with slime creature, whose established translation is 史莱姆 — jelly and slime are distinct DCSS monster types)
- **Rationale**: DCSS has four distinct amorphous monster families: jelly (果冻怪/果冻), slime (史莱姆/黏液), ooze (软泥), blob (凝胶团/酸液团). Translating jelly as 史莱姆 would lose the gameplay distinction between jelly-type and slime-type monsters. Royal Jelly→果冻王 keeps the boss in the 果冻 family while conveying its status as the jelly king.
- **Examples**: jelly → 果冻怪, azure jelly → 天蓝果冻怪, star jelly → 星之果冻

---

### D-A-030 — goblin / hobgoblin → 地精 / 大地精

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Terminology consistency audit
- **Choice**: 地精 (goblin), 大地精 (hobgoblin)
- **Rejected**: 大哥布林 (hobgoblin — previously in source.txt, inconsistent with the established goblin translation 地精)
- **Rationale**: 地精 is the standard D&D/Pathfinder convention. hobgoblin→大地精 follows the 大+base pattern for "greater" variants. Unified hobgoblin from 大哥布林 to 大地精.
- **Examples**: goblin → 地精, hobgoblin → 大地精

---

### D-A-031 — giant naming pattern (three sub-rules)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-05
- **Source**: Terminology consistency audit
- **Choice**: Three distinct patterns:
  - Standalone "giant" → **巨型**
  - "giant <animal/creature>" → **巨X** (prefix 巨)
  - "<element/type> giant" → **X巨人** (suffix 巨人)
- **Rejected**: Uniform 巨人 for all (doesn't match natural Chinese: 巨蛙 is more natural than 巨人蛙)
- **Rationale**: Chinese distinguishes between "a giant version of X" (巨X: 巨蛙, 巨蜥, 巨蟑螂) and "a giant made of X" (X巨人: 火巨人, 霜巨人, 石巨人). This mirrors English word order distinction.
- **Examples**: 
  - Standalone: giant → 巨型
  - Animal prefix: giant frog → 巨蛙, giant lizard → 巨蜥, giant cockroach → 巨蟑螂
  - Elemental suffix: fire giant → 火巨人, frost giant → 霜巨人, stone giant → 石巨人, cactus giant → 仙人掌巨人

---

### D-A-032 — cane toad → 海蟾蜍

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-08
- **Source**: Translation quality review — "cane toad → 甘蔗蟾蜍" analysis
- **Choice**: 海蟾蜍
- **Rejected**: 甘蔗蟾蜍 (literal translation of "cane toad", secondary alias in Chinese — less recognizable to players)
- **Rationale**: 海蟾蜍 (marine toad) is the standard Chinese common name for *Rhinella marina / Bufo marinus*, the real-world species that the monster is based on. Chinese Wikipedia lists 甘蔗蟾蜍 as a secondary alias. The project convention is to use the most widely recognized Chinese common name for real-world-based creatures, matching the approach for 牛蛙 (bullfrog) and 巨蛙 (giant frog).
- **Examples**: cane toad → 海蟾蜍
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
  - `dat/descript/zh/monsters.txt` ✅
- **Tracking issue**: (none — direct fix)
- **Resolved**: 2026-07-08

---

### D-A-033 — polter- root unification → 骚灵系

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms]
- **Choice**: Unify `polter-` root under 骚灵
  - `poltergeist → 骚灵`
  - `polterguardian → 骚灵护卫` (no change needed)
- **Rejected**: 吵闹鬼 (too literal, "noisy ghost" misses restless-spirit connotation); 喧灵系 (viable alternative, but 骚灵 is more established in Chinese gaming)
- **Rationale**: 骚灵 (restless spirit) is the standard Chinese fantasy translation for "poltergeist" — matches the German root "poltern" (to rumble/make noise). 吵闹鬼 is too literal and loses the ethereal quality. Unifying under 骚灵 makes `polterguardian` predictable from `poltergeist`.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅ (`poltergeist`)
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-A-034 — cacodemon → 恶灵恶魔

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms]
- **Choice**: 恶灵恶魔
- **Rejected**: 恶灵 (loses demon classification — 混入幽灵系); 恶灵魔 (unnecessary shortening)
- **Rationale**: Preserves both the "evil spirit" (恶灵) character of the original and the demon classification (恶魔). All other demon-type monsters use 恶魔 as their base classifier; `cacodemon` should not be an exception. 恶灵恶魔 keeps the unique flavor while maintaining terminological consistency.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-A-035 — fiend → 邪魔 (统一)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms]
- **Choice**: All fiends → 邪魔
  - `Ice Fiend → 冰霜邪魔`
  - `Brimstone Fiend → 硫磺邪魔`
  - `shadow fiend → 暗影邪魔`
- **Rejected**: 恶魔 (overlaps with demon classification, losing the distinct fiend identity); mixed 邪魔/恶魔 (inconsistent)
- **Rationale**: 邪魔 conveys a more malevolent/sinister connotation than the relatively neutral 恶魔 — appropriate for fiend-type creatures. The project distinguishes between demon, fiend, and devil as three separate creature families; using distinct classifiers preserves this distinction in Chinese.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅ (Ice Fiend, Brimstone Fiend, shadow fiend)
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-A-036 — vampire → 吸血鬼 (基名统一)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms]
- **Choice**: Base monster name `vampire → 吸血鬼`, compounds follow 吸血鬼 pattern
  - `vampire (monster) → 吸血鬼`
  - `vampire bat → 吸血鬼蝙蝠`
  - Existing: vampire knight/mage/bloodprince → 吸血鬼骑士/法师/血王子 (no change)
- **Rejected**: 吸血 (base form reads as verb/adjective "bloodsucking" rather than noun "vampire"; inconsistent with all compound forms)
- **Rationale**: The base monster name `vampire` is a noun (the creature), not an adjective. Using 吸血 for the base form creates a noun/adjective inconsistency with all compound forms (吸血鬼骑士, 吸血鬼法师) where 吸血鬼 is the noun prefix. Vampire bat is also a creature name, so follows the same pattern.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-A-037 — skeleton → 骷髅 (基名统一)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms] (P2)
- **Choice**: Unify all skeleton forms to 骷髅
  - `skeleton → 骷髅` (from 骸骨)
  - `large skeleton → 大型骷髅` (no change)
  - `small skeleton → 小型骷髅` (no change)
- **Rejected**: 骸骨 (formal/anatomical, less common in gaming); mixed 骸骨/骷髅 (inconsistent)
- **Rationale**: 骷髅 is the standard term for skeleton monsters in Chinese gaming culture. 骸骨 (skeletal remains/bones) is more anatomical and less idiomatic for a hostile creature. The compound forms already use 骷髅; unifying the base form eliminates the inconsistency.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-A-038 — wraith → 幽魂 (统一，区分 ghost)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms] (P2)
- **Choice**: All wraith forms → 幽魂
  - `wraith → 幽魂` (from 幽灵)
  - `the Wraith → 幽魂` (no change)
  - `freezing wraith → 冰冻幽魂` (from 冰冻幽灵)
  - `shadow wraith → 暗影幽魂` (from 暗影幽灵)
- **Rejected**: 幽灵 (overlaps with ghost/spectre, losing wraith's distinct identity)
- **Rationale**: 幽魂 (wraith/restless spirit) in Chinese gaming commonly denotes ethereal, life-draining undead — distinct from 幽灵 (ghost, more general). Using 幽魂 for wraiths preserves the undead subtype distinction and matches the unique monster `the Wraith` which already used 幽魂.
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

### D-B-012 — `X之球` as canonical orb naming pattern

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: [legacy issue 49 monster name terminology review][legacy-49-terms] (P2)
- **Choice**: Canonical monster orb naming pattern: `X之球`
  - `Orb of Destruction → 毁灭法球` (shared spell/projectile exception;
    governed by D-C-070)
  - `great orb of eyes → 巨眼之球` (no change)
  - `orb of entropy → 熵之球` (no change)
  - `orb of fire → 火焰之球` (no change)
  - `orb of winter → 寒冬之球` (no change)
  - `orb of Dispater → 迪斯帕特之球` (from 迪斯帕特之法球)
  - `Orb of Electricity → 电光球` (kept — short punchy spell name, not a monster entity)
  - `Orb of Zot → 佐特宝珠` (kept — unique key game object, not a monster)
- **Rejected**: using `X法球` as a general monster-orb pattern; mixed entity
  patterns without a consumer-specific reason.
- **Rationale**: `X之球` is the monster-entity pattern. `Orb of Destruction`
  is a spell/projectile display name rather than a monster entity and therefore
  follows the later D-C-070 ruling `毁灭法球`; Orb of Zot and Orb of
  Electricity retain their own object/spell conventions.
- **Scope**: All monster orbs (entity names, not spell names)
- **Tracking issue**: [legacy issue 49 `monster-name-terminology.md`][legacy-49-terms]
- **Resolved**: 2026-07-09

---

## Type-B: Rule Rulings (style/grammar/formatting conventions)

---

### D-B-001 — Brand genitive unified to 之

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 8][legacy-8] commit 3
- **Choice**: `Y之X` for all weapon/armour brand names (e.g., `flaming sword` → `火焰之剑`)
- **Rejected**: `Y的X` (colloquial form)
- **Rationale**: `之` is the literary/classical genitive marker appropriate for item names; `的` is colloquial and reads as lower register. Unified across all brands to avoid mixed styles.
- **Scope**: `item-name.cc` brand naming, all weapon/armour ego prefixes
- **Tracking issue**: [legacy issue 8][legacy-8]

---

### D-B-002 — comma_separated_line Chinese separators

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 8][legacy-8] commit 2
- **Choice**: `、` (U+3001) for list separator, `和` for final conjunction
- **Rejected**: English `, ` and ` and `
- **Rationale**: Chinese enumeration uses `、` between items and `和` before the last item. Using English separators reads as a formatting bug.
- **Scope**: All `comma_separated_line()` calls where the output is player-visible Chinese text
- **Tracking issue**: [legacy issue 8][legacy-8]

---

### D-B-003 — article_a Chinese skip

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 8][legacy-8] commit 1
- **Choice**: `article_a()` returns empty string in Chinese mode
- **Rejected**: Translating "a/an" as "一个" (over-specifies quantity)
- **Rationale**: Chinese has no articles. Adding `一个` where English uses `a/an` introduces unwanted quantification. Omission is the correct default.
- **Scope**: `english.cc:article_a()`
- **Tracking issue**: [legacy issue 8][legacy-8]

---

### D-B-004 — conj_verb Chinese disable

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 8][legacy-8] anti-pattern #2
- **Choice**: Never call `conj_verb()` on Chinese strings
- **Rejected**: Calling `conj_verb()` and getting garbled output (e.g., `"抓取s"`)
- **Rationale**: `conj_verb()` applies English conjugation rules (adding -s/-es/-ing suffix). Chinese has no verb conjugation — person/number/tense are expressed through particles and word order, not suffixes.
- **Scope**: All .cc files — this is a NEVER rule in `.agents/policies/i18n-safety.md`
- **Tracking issue**: [legacy issue 8][legacy-8]

---

### D-B-005 — Chinese no plural marking

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 8][legacy-8] commit 2
- **Choice**: Remove English plural `"s"` suffix logic in Chinese mode
- **Rejected**: Retaining English plural markers on Chinese text
- **Rationale**: Chinese nouns have no singular/plural distinction. Plurality is expressed through context, numbers, or measure words — never through noun suffixes.
- **Scope**: All string formatting that conditionally appends "s" based on count
- **Tracking issue**: [legacy issue 8][legacy-8]

---

### D-B-006 — Adverb position: BEFORE verb in Chinese

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: `docs/glossary.md`
- **Choice**: Adverbs always precede verbs in Chinese translations
- **Rejected**: English adverb placement (can be post-verbal)
- **Rationale**: Chinese word order is strictly modifier-before-modified. English allows adverbs after verbs; Chinese does not.
- **Scope**: All translation work
- **Tracking issue**: N/A (standing rule)

---

### D-B-007 — spell_title() changes do not affect DB keys

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 16][legacy-16]
- **Choice**: Database keys use `spell_english_names` (English), not `spell_title()` (Chinese).
  `spell_title()` translation revisions do not require syncing `zh/spells.txt` keys.
- **Rejected**: Chinese spell_title() as DB key source — causes key breakage on translation change
  and key collisions when two spells share the same Chinese name (e.g., Pain/Anguish both 痛苦).
- **Rationale**: English keys eliminate the translation-revision→key-breakage fragility.
  zh/spells.txt now matches all 9 other zh/ database files in using English keys.
- **Scope**: `ability.cc` (ABIL_SIF_MUNA_REPEAT_EXEGESIS), `zh/spells.txt` keys
- **Note**: [Legacy issue 16][legacy-16] listed 3 "missing" spells (Gell's Gravity, Unleash Destruction, Stoneshock)
  whose EN keys do not exist in the 0.34.1 spells.txt database. These were likely misidentified
  or refer to spells removed/renamed in earlier versions. No action needed.
- **Tracking issue**: [legacy issue 16][legacy-16]

---

## Type-C: Batch Rulings (large-scale translation sets)

---

### D-C-001 — Skill titles (216 items)

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 7][legacy-7]
- **Choice**: Full Chinese translation of all 216 skill rank titles via `zh_skill_titles` map
- **Rejected**: Partial translation or machine-only translation
- **Rationale**: Skill titles are high-visibility UI text. Each title was manually translated with attention to rank hierarchy and thematic consistency within each skill.
- **Scope**: `skills.cc:zh_skill_titles` map + `skill_title_by_rank()` lookup
- **Tracking issue**: [legacy issue 7][legacy-7]

---

### D-C-002 — Spell name fixes (6 items)

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-06-26
- **Source**: i18n-improve (`_spell_review/impl_plan.md`)
- **Choice**: 6 spell name corrections:
  - MERCURY_ARROW: 水银箭 → 汞矢 (P0 — 与 QUICKSILVER_BOLT 重名)
  - BLINK_RANGE: 范围闪烁 → 退避闪烁 (P1 — "范围"误解核心效果)
  - ENGLACIATION: 代谢冻结 → 深度冻结 (P1 — "代谢"与冰冻效果冲突)
  - HIBERNATION: 施法冬眠 → 冬眠 (P1 — 唯一带"施法"前缀，破坏一致性)
  - BOULDER: 布罗姆之滚石 → 布罗姆之碾压巨石 (P1 — 丢失 Barrelling 含义)
  - SUMMON_DRAGON: 召唤龙 → 召唤巨龙 (P2 — 与"龙之呼唤"区分不足)
- **Rejected**: Original translations (inaccurate, inconsistent, or unidiomatic)
- **Rationale**: Each correction addressed a specific quality issue: inaccurate element description, missing nuance, unidiomatic compound formation, or naming inconsistency within the spell list.
- **Scope**: `spl-data.h` spell name definitions
- **Tracking issue**: i18n-improve

---

### D-C-003 — Item base names (200 items, including 10 dragon scales)

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 10][legacy-10]
- **Choice**: Chinese `item_base_name()` mapping for all item types
- **Rejected**: English-only item names in Chinese mode
- **Rationale**: Item names are Type I static display data — must be translated at the data layer for consistency.
- **Scope**: `item-name.cc:item_base_name()`
- **Tracking issue**: [legacy issue 10][legacy-10]
- **Resolved**: 2026-06-27

---

### D-C-004 — Portal .des file messages (~40 items)

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 9][legacy-9]
- **Choice**: Chinese initmsg/finalmsg for all 13 portal vault .des files
- **Rejected**: English-only portal messages
- **Rationale**: Portal entry/exit messages are player-visible atmospheric text. Uses `crawl.language()` Lua function for runtime language selection.
- **Scope**: `dat/des/variable/*.des` portal files
- **Tracking issue**: [legacy issue 9][legacy-9]
- **Resolved**: 2026-06-27

---

### D-C-006 — lightning rod → 雷击杖

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-08
- **Source**: Translation quality review — "避雷针" analysis
- **Choice**: 进攻物品 `lightning rod → 雷击杖`。
- **Rejected (item scope)**: 避雷针 (contradicts item's offensive function — 避 = avoid/protect, but the item shoots lightning at enemies), 引雷针 (better semantics but 针 still misrepresents rod)
- **Rationale**: 雷击 (lightning strike) accurately describes the item's offensive function. 杖 (rod/staff) matches the physical form better than 针 (needle). Consistent with how other rod-like items are named in Chinese.
- **Scope / god-title exception (2026-11-01)**: 本裁定的雷击与杖形论据仅适用于主动向敌人施放雷击的物品。Qazlal 的同形信徒称号 `Lightning Rod` 属风暴灾害主题中的人物隐喻，沿用“避雷针”，并不承诺避雷免伤，也不是一根主动发射雷击的器物。现有 `C_("god title", ...)` 消费使用独立 `god title|Lightning Rod → 避雷针`，plain 物品键仍为雷击杖；英文称号、物品查找身份和源码接口不变。
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅
- **Tracking issue**: (none — direct fix)
- **Resolved**: 2026-07-08

---

### D-C-007 — Spell name revision: Bolt 系列去多余"之"

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: spell naming rules batch review (Bolt series)
- **Choice**: 6 Bolt系列法术去掉非必要的"之"——属性/材质修饰语前置，符合规则 §6.3:
  - Bolt of Devastation: 毁灭之箭 → 毁灭箭
  - Bolt of Draining: 吸取之箭 → 吸取箭
  - Bolt of Flesh: 血肉之箭 → 血肉箭
  - Bolt of Light: 光之箭 → 光箭
  - Doom Bolt: 厄运之箭 → 厄运箭
  - Sojourning Bolt: 旅居之箭 → 旅居箭
- **Rejected**: 保留原译（违反§6.3 "of不机械译成之"原则）
- **Rationale**: 系列基准词根为"箭"（火焰箭/寒冰箭/岩浆箭），其余成员应保持同构。"毁灭""吸取""血肉"等为属性修饰而非专名领属，不应使用"之"
- **Scope**: `dat/i18n/zh/source.txt` Bolt系列条目，`docs/glossary.md` Section 十三
- **Affected decisions**: D-C-002 (非重叠，不冲突)

---

### D-C-008 — Spell name revision: Cloud 重名拆分

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: spell naming rules batch review (Cloud系列)
- **Choice**: 2对重名Cloud法术拆分:
  - Noxious Cloud: 毒云 → 毒瘴云（消除与Poisonous Cloud重名，与Noxious Breath毒瘴吐息词根一致）
  - Mephitic Cloud: 瘴气云 → 迷瘴云（消除与Miasma Cloud重名；“迷”指混乱效果）
- **Rejected**: 保留两对重名（违反§5.4 不同英文法术不得同中文名）
- **Rationale**: Poisonous Cloud保留“毒云”，当前为产生毒伤与中毒云的L5怪物法术；Noxious Cloud改为“毒瘴云”，当前为沼泽龙产生混乱云的呼气法术。Miasma Cloud保留“瘴气云”仅作为已移除兼容标题；Mephitic Cloud改为“迷瘴云”突出其混乱效果
- **Scope**: `dat/i18n/zh/source.txt` Cloud条目
- **Current-state correction**: 2026-07-25 经 D-C-015 复核，纠正旧记录中的
  `nausea` 与“L6玩家法术”两项过时事实；原重名拆分裁定继续有效。

---

### D-C-009 — Spell name revision: Call 系列统一"呼唤"

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: spell naming rules batch review (Call系列)
- **Choice**: 5个Call法术统一为"呼唤"词根（与既有的Dragon's Call→"龙之呼唤"对齐）:
  - Call Imp: 召唤小恶魔 → 呼唤小恶魔
  - Call Canine Familiar: 召唤犬类使魔 → 呼唤犬类使魔
  - Call Tide: 召唤潮汐 → 呼唤潮汐
  - Call Lost Souls: 召唤迷失灵魂 → 呼唤迷失灵魂
  - Call of Chaos: 混沌召唤 → 混沌呼唤
- **Rejected**: 保留"召唤"译法（混淆Call与Summon的英文原意差异）
- **Rationale**: Call不同于Summon——Call是"呼唤/召唤某一实体前来"，Summon是"召唤创造实体"。英文系列内部及Dragon's Call已用"呼唤"；统一后可清晰区分两个词根
- **Scope**: `dat/i18n/zh/source.txt` Call系列条目
- **Note**: Call Down Damnation 不在本系列内——该法术是Down + Damnation，"降下天谴"不涉及呼唤
- **Current-state correction**: 2026-07-25 经 `D-C-016` 复核，本系列按
  完整 inventory 扩展为 10 项现行标题；`Call Down Lightning` 与
  `Call Down Damnation` 都是短语动词 `call down → 降下`，不属于
  “呼唤”词根。原 5 项改名继续有效。

---

### D-C-010 — Spell name revision: 杂项

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: spell naming rules batch review
- **Choice**: 11项杂项修正:
  - Pyre Arrow: 火葬之箭 → 烈火箭（"火葬"文化联想误导）
  - Searing Breath: 灼热之息 → 灼热吐息（Breath系列词根统一）
  - Call Down Damnation: 降下诅咒 → 降下天谴（L9法术强度匹配）
  - Brothers in Arms: 战友召唤 → 战友（原译多余"召唤"）
  - Vanquished Vanguard: 被征服的先锋 → 败军先锋（生硬直译）
  - Summon Minor Demon: 召唤小恶魔 → 召唤次级恶魔（消除与Call Imp重名）
  - Eringya's Noxious Bog: 埃林吉亚之有毒沼泽 → 埃林吉亚之毒沼（去冗余）
  - Eringya's Surprising Crocodile: 埃林吉亚之惊喜鳄鱼 → 埃林吉亚之意外鳄鱼（"惊喜"含正面色彩）
  - Regenerate Other: 治愈他人 → 再生他人（消除与Heal Other重名）
  - Discord: 混乱 → 纷乱（消除与Confuse重名）
  - Anguish: 痛苦 → 哀痛（消除与Pain重名）
- **Scope**: `dat/i18n/zh/source.txt`, `docs/glossary.md`

---

### D-C-011 — Spell name revision: 新增缺失法术

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: source.txt missing entries identified during batch review
- **Choice**: 新增12条缺失的source.txt条目:
  - Fireball: 火球, Haste: 加速, Sting: 毒刺, Silence: 沉默,
  - Sign of Ruin: 毁灭征兆, Foxfire: 狐火, Agony: 剧痛,
  - Golden Breath: 金龙吐息, Condensation Shield: 凝结之盾,
  - See Invisible: 侦测隐形, Throw: 投掷, Vortex: 漩涡
- **Scope**: `dat/i18n/zh/source.txt`

---

### D-C-012 — Spell name revision: 元素召唤统一

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: spell naming rules batch review — 元素系列
- **Choice**: 3个元素召唤法术名称统一为短元素名，与实体名称匹配:
  - Summon Air Elementals: 召唤空气元素 → 召唤气元素
  - Summon Fire Elementals: 召唤火焰元素 → 召唤火元素
  - Summon Earth Elementals: 召唤大地元素 → 召唤地元素
- **Rejected**: 保留长格式（与其他元素"水元素/铁元素"格式不一致）
- **Rationale**: 实体名（air elemental→气元素, fire elemental→火元素, earth elemental→地元素）使用单字前缀+元素，法术名应复用。Water/Iron已为"水元素/铁元素"，Air/Fire/Earth不应使用"空气/火焰/大地"长格式
- **Scope**: `dat/i18n/zh/source.txt`, `docs/glossary.md`
- **Historical note (superseded by D-A-043)**: 当时因相关状态文本使用“催眠”而
  暂缓单改法术名；其中“L2”及“全部 12 处”的记录也已不符合当前数据。

---

### D-C-013 — Spell name revision: Blink 系列使役结构与生命周期

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: Blink 系列逐项复审；对照当前 `spl-data.h`、英文法术描述及位移实现
- **Choice**:
  - 保留系列核心词根 `Blink → 闪烁`，并将 8 项现行法术与 1 项已移除兼容记录分开登记。
  - `Blink Allies Away`：闪烁盟友远离 → **使盟友闪烁远离**。
  - `Blink Allies Encircling`：闪烁盟友包围 → **使盟友闪烁合围**。
  - `Blink Other`：闪烁他人 → **使他人闪烁**。
  - `Blink Other Close`：闪烁他人接近 → **使他人闪烁靠近**。
  - 保留 `Blink → 闪烁`、`Blink Away → 远离闪烁`、`Blink Close → 接近闪烁`、`Blink Range → 退避闪烁`、`Controlled Blink → 受控闪烁`。
- **Mechanism basis**: 四项修订法术均由施法者使盟友或目标发生闪烁位移，旧译把不及物的“闪烁”机械置于受事者之前，弱化或混淆了使役关系。`Blink Allies Away` 使靠近敌人的盟友闪烁至更远位置；`Blink Allies Encircling` 将 3–6 名盟友移动至目标敌人的相邻格形成合围；`Blink Other` 使目标敌人进行无法以意志抵抗的随机短距闪烁；`Blink Other Close` 使目标敌人向施法者闪烁靠近一小段距离。
- **Rejected**:
  - “盟友远离闪烁”“盟友环绕闪烁”“他人闪烁”：弱化施法者对受事者的使役关系。
  - “闪送盟友远离／合围”“闪送他人”：丢失已确认的 Blink 系列“闪烁”词根。
  - “盟友退避闪烁”：与 `Blink Range → 退避闪烁` 的特殊机制混淆。
  - “使盟友闪烁包围”：结果补语生硬；“使他人接近闪烁”可能被理解为在近处闪烁；“使他人闪烁近身”误示目标必定抵达相邻格；“使敌人闪烁”不必要地把较中性的 `Other` 改写为机制限定。
- **Lifecycle**: `Controlled Blink` 仅存在于 `TAG_MAJOR_VERSION == 34` 的 `AXED_SPELL` 与存档兼容路径，不是现行可施放法术，也没有现行英中描述。历史标题“受控闪烁”保留，但不计入 8 项现行成员；当前仍存在的同名实现辅助函数用于物品路径，不改变该法术的已移除状态。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/decisions.md`
- **Integrity note**: TextDB 键大小写折叠，故不新增重复的 `Vortex` 键；
  由既有通用 `vortex/vortices` 键统一提供“漩涡”译值。

---

### D-C-014 — Spell name revision: Bolt 系列词根、生命周期与描述校准

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: Bolt 系列逐项复审；对照当前英文法术描述、现行法术登记及命中效果实现
- **Choice**:
  - 确认常规现行法术的系列词根 `Bolt → 箭`，并将 16 项现行法术与 3 项已移除／TAG 34 兼容记录分开登记。
  - `Bolt of Draining`：吸取箭 → **衰竭箭**。这里的 Drain 是负能量造成的“衰竭”状态，不会把生命或魔力转给施法者。
  - `Sojourning Bolt`：旅居箭 → **羁旅箭**。新译保留旅途、漂泊之意，同时避免“旅居”偏向定居生活的静态语感。
  - 保留其余 14 项现行标题：`Blinkbolt → 闪烁箭`、`Bolt of Cold → 寒冰箭`、`Bolt of Devastation → 毁灭箭`、`Bolt of Fire → 火焰箭`、`Bolt of Flesh → 血肉箭`、`Bolt of Light → 光箭`、`Bolt of Magma → 岩浆箭`、`Corrosive Bolt → 腐蚀箭`、`Doom Bolt → 厄运箭`、`Electrical Bolt → 电击箭`、`Lightning Bolt → 闪电箭`、`Quicksilver Bolt → 水银箭`、`Thunderbolt → 雷击`、`Venom Bolt → 毒液箭`。
- **Form exceptions**:
  - `Blinkbolt → 闪烁箭` 保留复合词的既有标题，不机械拆写。
  - `Thunderbolt → 雷击` 是固定词形例外，不改成“雷箭”。
- **Lifecycle boundary**: `Bolt of Inaccuracy → 偏差箭矢`、`Explosive Bolt → 爆裂弩矢`、`Random Bolt → 随机箭矢` 仅作为已移除／TAG 34 兼容标题暂沿用，不计入 16 项现行成员或现行词根统计。现有证据不足以确认其历史机制，本裁定不声称已完成机制审阅。
- **Rejected**:
  - 将现行 Bolt 一律译为“束”：会把系列标题误收窄为 beam 形态，并破坏既有“箭”词根。
  - 将现行 Bolt 一律译为“弩矢”：英文没有 crossbow 语义，且会凭空加入武器来源。
  - 保留“吸取箭”：暗示生命或魔力被转移给施法者，与实际衰竭效果不符。
  - 保留“旅居箭”：静态定居语感弱化了法术的旅途意象。
- **Description corrections**:
  - `Bolt of Draining`：恢复仅影响 `living creature` 的限定，并准确说明负能量伤害会造成衰竭。
  - `Corrosive Bolt`：恢复 `highly-corrosive` 的强腐蚀修辞。
  - `Doom Bolt`：删除未实现的“穿透性负能量束”和“毁灭”效果，改为由受诅恶意凝聚而成的箭并施加厄运。
  - `Quicksilver Bolt`：删除错误的“部分无视护甲”，改为驱散能量可能移除目标的部分魔法效果。
  - `Sojourning Bolt`：删除虚构的多维弹跳；完整保留穿透且不稳定的双射能量、命中后延迟传送，以及以玩家为目标时将受害者移向施法者盟友并尽可能捎上施法者的特殊逻辑。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/decisions.md`
- **Affected decisions**: 补充并更新 D-C-007；其“去多余之”的结构裁定仍有效。

---

### D-C-015 — Spell name review: Cloud 后缀系列、生命周期与描述校准

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: Cloud 词形系列逐项复审；对照当前 `spl-data.h`、英中描述、云类型及命中效果实现
- **Choice**:
  - 确认现行 `X Cloud` 后缀系列的中心词根 `Cloud → 云`。
  - 保留 8 项现行标题：`Flaming Cloud → 燃烧云`、`Freezing Cloud → 冰冻云`、`Ink Cloud → 墨云`、`Mephitic Cloud → 迷瘴云`、`Noxious Cloud → 毒瘴云`、`Petrifying Cloud → 石化云`、`Poisonous Cloud → 毒云`、`Spectral Cloud → 幽灵云`。
  - `Mephitic Cloud` 与 `Noxious Cloud` 都生成以混乱为主效果的 `CLOUD_MEPHITIC`，但前者是玩家使用的瓶式小范围爆炸，后者是沼泽龙的大型呼气云；`Poisonous Cloud` 则生成造成毒伤与中毒的 `CLOUD_POISON`。三者名称须保持区分。
- **Lifecycle boundary**:
  - `Miasma cloud → 瘴气云`、`Poison cloud → 毒气云`、`Fire cloud → 火云`、`Steam cloud → 蒸汽云` 仅作为已移除／TAG 34 兼容标题暂沿用。当前没有 metadata、描述或实现足以完成其历史机制复核。
  - `Cloud Cone → 云雾锥` 同样仅为已移除兼容标题且机制证据不足。英文中心词是 `Cone`，因此它不属于 `X Cloud` 后缀系列，但仍保留在全法术词形索引中。
  - 现行 `Flaming Cloud` 与已移除 `Fire cloud` 是不同生命周期的独立身份，不得因都关联火焰云类型而合并。
- **Rejected**:
  - 将 `Mephitic Cloud`、`Noxious Cloud`、`Poisonous Cloud` 合并为同一中文名：会掩盖混乱云与毒伤云，以及不同投送方式的玩法差异。
  - 以现行 cloud type、吐息或辅助实现反推五项已移除法术的历史机制。
  - 把 `Cloud Cone` 计入 `X Cloud` 后缀词根统计：其中心词是 `Cone`。
  - 将“冰冻云”改成“冻结云”、将“幽灵云”改成说明式机制标题：均无足够辨识收益。
- **Description corrections**:
  - `Mephitic Cloud`：恢复脆弱瓶爆炸的投送方式，并将英文 `creatures` 完整译为“生物”。
  - `Petrifying Cloud`：恢复“受钙化尘雾影响超过片刻才石化”的触发条件，不再误写为石化持续时间。
  - `Flaming Cloud` 与 `Poisonous Cloud`：恢复英文 `large`／`great` 的规模信息。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/decisions.md`
- **Affected decisions**: 更新 D-C-008 的当前事实；其消除重名的标题裁定继续有效。

---

### D-C-016 — Spell name review: Call 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英文描述及各法术实际实现逐项复核
- **Scope**: 10 项现行标题：
  - `Call Canine Familiar → 呼唤犬类使魔`
  - `Call Down Damnation → 降下天谴`
  - `Call Down Lightning → 降下闪电`
  - `Call Imp → 呼唤小恶魔`
  - `Call Lost Souls → 呼唤迷失灵魂`
  - `Call of Chaos → 混沌呼唤`
  - `Call Tide → 呼唤潮汐`
  - `Dragon's Call → 龙之呼唤`
  - `Druid's Call → 德鲁伊呼唤`
  - `Hunting Call → 狩猎呼唤`
- **Choice**:
  - 保留前述九项标题。
  - `Druid's Call` 由“德鲁伊召唤”改为“德鲁伊呼唤”；实现会把同层既有
    林地生物移到目标附近，并不创造召唤物。
  - `call/call upon` 表示发出呼唤、号令或祈请时保留“呼唤”词根；
    `call down` 作为短语动词固定译为“降下”，不机械套用词根。
- **Rejected**:
  - 所有 `Call` 一律译为“召唤”：抹去呼唤既有实体、号令盟友和祈请力量
    与 `Summon` 创造召唤物之间的原名差异。
  - “呼唤天谴／呼唤闪电”：误解 `call down` 的短语结构。
  - “德鲁伊召唤”：对当前召回同层既有生物的机制有明确误导。
- **Description corrections**: 恢复犬类使魔重施时清除中毒、提前攻击和
  横扫相邻敌人的效果；明确天谴仅波及相邻生物且通常由能降下天谴者免疫；
  修正小恶魔、迷失灵魂、潮汐、龙之呼唤及狩猎呼唤的遗漏或生硬表述。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Affected decisions**: 完整复核并扩展 D-C-009；其 5 项既有改名继续有效。

---

### D-C-017 — Spell name review: Summon 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、召唤实现与实体映射逐项复核
- **Scope**: 42 项含独立 `Summon` 词形的标题；34 项现行、8 项
  `TAG_MAJOR_VERSION == 34` 已移除兼容
- **Choice**:
  - 26 项现行标题保留；
  - 8 项现行标题重译：
    - `Summon Greater Demon`: 召唤高级恶魔 → **召唤高等恶魔**
    - `Summon Ufetubus`: 召唤乌菲图布斯 → **召唤乌菲特布斯**
    - `Summon Sin Beast`: 召唤罪兽 → **召唤罪孽兽**
    - `Summon Holies`: 召唤圣灵 → **召唤神圣生物**
    - `Summon Mana Viper`: 召唤魔力蝰蛇 → **召唤魔力毒蛇**
    - `Summon Emperor Scorpions`: 召唤帝蝎 → **召唤帝王蝎**
    - `Summon Executioners`: 召唤行刑者 → **召唤处刑人**
    - `Summon Seismosaurus Egg`: 召唤震龙蛋 → **召唤地震龙蛋**
  - 8 项已移除兼容标题因机制证据不足暂沿用。
- **Series rule**: 现行 `Summon` 稳定译为“召唤”；召唤具体当前实体时，
  标题必须复用实体显示名。已移除兼容标题不反向约束现行实体词。
- **Rationale**: 七项修正消除标题与现行实体映射的分裂；`Summon Holies`
  实际召出天使、智天使、德瓦或奥法等神圣生物，“圣灵”会误示为灵体或
  特定宗教概念。其余标题与召出的实体、群体、幻象或位面效果一致。
- **B1 复核（D-C-132）**：上述例举中的“奥法”现称“座天使”。召唤神圣生物
  的标题与涵盖范围沿用本裁决。
- **Description corrections**: 按当前英文描述与实体词同步修正
  `Summon Horrible Things` 的过时智力机制、`Summon Mana Viper` 的
  量词歧义、`Summon Mortal Champion` 的机制遗漏，以及关联实体名和
  确定性病句；并将直接关联的魔力毒蛇出现消息、处刑人状态与神罚文本
  同步到同一实体词。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `crawl-ref/source/dat/descript/zh/status.txt`
  - `crawl-ref/source/dat/descript/zh/gods.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Affected decisions**: 复核并确认 `D-C-012` 的现行元素召唤名称；
  补充现行与已移除兼容标题的生命周期边界。

---

### D-C-018 — Spell name review: Breath 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **后续调整**：D-C-103 完成四个地狱专名的全依赖组统一后，Dis 限定实体及吐息使用“迪斯”词根；以下旧选择保留为历史记录，其余吐息裁决不变。
- **Source**: 511 项 spell inventory、当前英中法术/能力描述、zap 实现、
  地狱巨蛇分支技能表与实体映射逐项复核
- **Scope**: 22 项含独立 `Breath` 词形的标题；20 项现行、2 项
  `TAG_MAJOR_VERSION == 34` 已移除兼容
- **Choice**:
  - 14 项现行标题保留；
  - 6 项现行标题重译：
    - `Cold Breath`: 寒冷吐息 → **寒霜吐息**
    - `Combustion Breath`: 燃烧吐息 → **爆燃吐息**
    - `gehenna serpent of hell breath`: 火焚地狱蛇之吐息 →
      **欣嫩谷地狱巨蛇吐息**
    - `cocytus serpent of hell breath`: 冰狱蛇之吐息 →
      **悲叹河地狱巨蛇吐息**
    - `dis serpent of hell breath`: 铁城蛇之吐息 →
      **铁城地狱巨蛇吐息**
    - `tartarus serpent of hell breath`: 悲叹地狱蛇之吐息 →
      **塔尔塔罗斯地狱巨蛇吐息**
  - 2 项已移除兼容标题因当前描述与实现均不存在而暂沿用。
- **Series rule**: 法术标题中的 `Breath` 稳定后置为“吐息”；标题明确
  指向具体实体变体时，复用完整的分支限定实体名，不另造简称。
- **Rationale**: `Cold Breath` 复用既有能力术语
  `Breathe Frost → 吐息寒霜`，并继续与能封冰的 `Glacial Breath`
  区分；`Combustion Breath` 射出的挥发余烬会在触及每个生物时爆炸，
  “爆燃”比泛称“燃烧”更准确。其余现行标题准确概括实际吐息。
  `Golden Breath` 仅由非龙人龙形态使用，对应金龙的火、冰、毒三重
  吐息，保留“金龙吐息”；4 个地狱巨蛇标题则复用已确认的分支实体名。
- **Description corrections**: 补回 `Miasma Breath` 只影响活物的条件；
  将 `Noxious Breath` 的 vapour 从“蒸汽”修正为“毒雾”，并保留毒素
  抵抗、混乱及随等级扩展范围和持续时间的机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `crawl-ref/source/dat/descript/zh/ability.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Related entity sync**: `Serpent of Hell (%s)` 同步为
  “地狱巨蛇（%s）”，与 `Serpent of Hell → 地狱巨蛇` 一致。

---

### D-C-019 — Spell name review: Dart 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、英中描述、zap 数据与实际使用者逐项复核
- **Scope**: 2 项现行标题，无已移除兼容成员
- **Choice**:
  - `Magic Dart → 魔法飞弹` 保留；
  - `Slug Dart` 由“弹丸飞镖”重译为 **“蛞蝓飞镖”**。
- **Series rule**: 普通 `Dart` 作为尖细投射物时译为“飞镖”；但
  `Magic Dart` 的原文描述明确称其为必中魔法射弹，保留稳定固定译名
  “魔法飞弹”，不为表面统一牺牲意象与辨识度。
- **Rationale**: `Slug Dart` 是飞镖蛞蝓的天生攻击，发射硬化甲壳质
  尖镖；zap 颜色也明确与蛞蝓自身颜色一致。旧译“弹丸飞镖”把 slug
  错解为弹丸并重复表达投射物；“蛞蝓飞镖”保留原名对使用者的双关，
  同时复用 `dart slug → 飞镖蛞蝓` 的实体词。
- **Rejected**:
  - “魔法飞镖”：破坏 `Magic Dart` 已稳定的魔法射弹意象。
  - “弹丸飞镖”：误解 slug，并形成近义重复。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-020 — Spell name review: Shadow/Shadows 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、Dithmenos shadow
  mimic 调度与各法术实现逐项复核
- **Scope**: 13 项含独立 `Shadow` 或 `Shadows` 词形的标题；12 项现行、
  1 项 `TAG_MAJOR_VERSION == 34` 已移除兼容；连写的 `Shadowball`
  不属于该机械边界
- **Choice**: 12 项现行标题全部保留；`Weave Shadows` 因当前描述和实现
  均不存在而暂沿用。
- **Series rule**: 此系列的 `Shadow/Shadows` 稳定译为“暗影”；后接实体、
  投射物或效果名时使用自然中文定中结构。
- **Rationale**: 现行标题准确表达复制生物、投射物、墙角袭击、范围风暴、
  延时棱镜、召唤物、炮塔、束缚、减速及范围伤害等实际机制。
  `Shadow Shot → 暗影射击` 虽也可提议“暗影弹”，但原名采用动作名且
  现译没有机制误导，不为纯风格偏好改名。
- **Description corrections**: 依当前英文与实现修正 10 项旧描述，恢复
  墙角触发、随机多目标、无视护甲、延时爆炸、提前摧毁减伤、缠绕、
  投射物类型、可见敌人比例、直线减速、强者更快恢复与固定炮塔等信息。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-021 — Spell name review: Throw 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、zap 与怪物施法实现逐项复核
- **Scope**: 8 项含独立 `Throw` 词形的标题；7 项现行、1 项
  `TAG_MAJOR_VERSION == 34` 已移除兼容
- **Choice**: 7 项现行标题全部保留；已移除的 `Throw → 投掷` 因当前
  描述与实现均不存在而暂沿用。
- **Series rule**: 标题动词 `Throw` 稳定译为“投掷”；实际表现使用
  fire/hurl 等实现动词不改变标题词根。
- **Rationale**: 火焰、冰霜、冰柱、倒刺、盟友、流星索和小丑派均准确
  标示投掷对象。`Throw Klown Pie → 投掷小丑派` 保留 Killer Klown
  的专属物件意象，又不会误示为投掷小丑本体。
- **Description corrections**: 修正 5 项旧描述，恢复 `Throw Ally` 的
  施法者/落点关系、倒刺移动伤害、巨型流星索无视体型的束缚、冰片
  一半伤害无视寒冷抗性，以及小丑派六类不可抵抗临时效果并删除旧机制。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-022 — Spell name review: Beam 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、目标选择及双段 beam
  实现逐项复核
- **Scope**: 2 项以独立 `Beam` 结尾的现行标题；`Shadow Beam` 已由
  `D-C-020` 审阅，本批复用机制未变化的证据
- **Choice**:
  - `Plasma Beam → 等离子光束` 保留；
  - `Shadow Beam → 暗影光束` 保留（复用 `D-C-020`）。
- **Series rule**: 表示连续束状投射物的 `Beam` 稳定译为“光束”。
- **Rationale**: `Plasma Beam` 自动选择最远敌人之一，先发射穿透性
  电击束并无视一半护甲，再沿同一路径追加火焰束；“等离子光束”忠实于
  原名且不遗漏形态。无需添加原名没有的“雷火”等机制说明词。
- **Description corrections**: 将“穿透一半防具”修正为“无视目标一半的
  护甲”，并明确火焰束沿同一路径随后射出。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-023 — Spell name review: Gaze 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与怪物凝视实现逐项复核
- **Scope**: 7 项含独立 `Gaze` 词形的现行标题，无已移除兼容成员
- **Choice**: 6 项标题保留；`Draining Gaze` 由“吸取凝视”重译为
  **“衰竭凝视”**。
- **Series rule**: `Gaze` 稳定后置为“凝视”；`draining` 若施加
  Drain/衰竭而没有把生命或魔力转移给施法者，译为“衰竭”，不用“吸取”。
- **Rationale**: `Draining Gaze` 以负能量按最大生命比例施加衰竭，
  不治疗施法者；旧名会误示生命转移。`Antimagic Gaze` 则确实汲取魔力
  并治疗施法者，但标题重点是反魔法效果，现译准确。其余标题直接对应
  麻痹、困惑、虚弱、玻璃化和变异效果。
- **Description corrections**: 重译 `Draining Gaze` 与
  `Mutagenic Gaze` 的过时描述，并统一 7 项关于 line of sight 与
  line of fire 的表述；补回比例衰竭、能量积累、爆炸和不可抵抗等机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-024 — Spell name review: Touch 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与施法实现逐项复核
- **Scope**: 2 项含独立 `Touch` 词形的现行标题，无已移除兼容成员
- **Choice**: `Agonising Touch → 剧痛之触` 与
  `Confusing Touch → 困惑之触` 均保留。
- **Series rule**: 此系列的名词性 `Touch` 后置译为“之触”。
- **Rationale**: 前者直接将相邻生物生命减半但不致死，后者给惯用手附魔，
  通过不造成伤害的触碰尝试使目标困惑；两个标题都准确概括结果与施法
  方式，不需要把全部限制写入名称。
- **Description correction**: 为 `Confusing Touch` 补回 dominant hand
  的“惯用手”限定。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-025 — Spell name review: Arrow 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、zap 与 beam 实现逐项复核
- **Scope**: 4 项以独立 `Arrow` 结尾的现行标题，无已移除兼容成员
- **Choice**: 保留 `Poison Arrow → 毒箭`、`Stone Arrow → 石箭`、
  `Pyre Arrow → 烈火箭` 与 `Mercury Arrow → 汞矢`。
- **Series rule**: 投射物形态明确为 arrow 的标题通常后置为“箭”；
  `Mercury Arrow → 汞矢` 是为避免与 `Quicksilver Bolt → 水银箭`
  重名而保留的辨识性例外。
- **Rationale**: `Mercury Arrow` 与 `Quicksilver Bolt` 的英文名称、
  伤害类型和附加效果均不同，不能合并为同一中文名。旧裁定 `D-C-002`
  已用“汞矢”保留 mercury 与 quicksilver 的词面差异，本次机制复核未发现
  足以推翻它的误导。其余三项分别准确对应剧毒魔法箭、岩刺投射物和会
  附着目标的液态火焰。
- **Description corrections**: 用当前机制重译 `Mercury Arrow` 的过时
  气态汞描述；修正 `Poison Arrow` 的抗性术语和伤害比例表述、
  `Pyre Arrow` 的附着条件及中文语病，并使 `Stone Arrow` 与
  `sharp spine of rock` 对齐。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Affected decisions**: 复核并保留 `D-C-002` 的 Mercury Arrow
  消除重名裁定。

---

### D-C-026 — Spell name review: Flame/Flames 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与火焰效果实现逐项复核
- **Scope**: 10 项含独立 `Flame` 或 `Flames` 词形的标题；7 项现行、
  3 项已移除兼容
- **Choice**: 9 项标题保留；`Stoke Flames` 由“煽动火焰”重译为
  **“煽旺火焰”**。通常采用“火焰”，在
  `Inner Flame → 内焰`、`Cleansing Flame → 净化之焰`、
  `Ring of Flames → 烈焰之环` 等凝练复合名称中保留“焰／烈焰”变体。
- **Series rule**: `Flame/Flames` 的核心语义统一为“火焰”；“焰”是
  不改变机制含义的紧凑词形，不强制把已经自然且可辨识的复合标题机械
  改成同一字面后缀。
- **Rationale**: 7 项现行法术分别对应小团火焰、黏着燃烧物、神圣火环、
  目标体内火焰、神圣净化爆发、煽旺成蔓延炼狱及向外扩张的火焰波；
  “煽旺”准确表达 `stoke` 的添燃料使火势更旺，而旧译“煽动”通常用于
  挑动情绪或事端，动宾搭配生硬。其余当前标题准确概括核心效果。
  3 项已移除兼容成员没有当前描述或实现，不用历史记忆反推重译。
- **Description corrections**: 为 `Inner Flame` 补回目标每次被击中时
  也会释放火焰的机制；清理 `Sticky Flame` 非实体附着条件中的中文语病。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Affected decisions**: `Throw Flame` 复用 `D-C-021` 的未变化证据，
  不重复计入全量进度。

---

### D-C-027 — Spell name review: Form 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前生命周期与兼容记录逐项复核
- **Scope**: 6 项以独立 `Form` 结尾的标题，全部为
  `TAG_MAJOR_VERSION == 34` 已移除兼容记录
- **Choice**: `Hydra Form → 多头蛇变形`、`Spider Form → 蜘蛛变形`、
  `Ice Form → 寒冰变形`、`Statue Form → 石像变形`、
  `Storm Form → 风暴变形` 与 `Dragon Form → 巨龙变形` 均暂沿用。
- **Series rule**: 此组历史标题稳定采用 `Form → 变形`；该规则仅说明
  当前兼容标题的一致性，不把已移除法术的历史机制当作现行事实。
- **Rationale**: 六个中文标题都准确表达相应目标形态，内部结构一致；
  但当前源码只保留 `AXED_SPELL` 身份，没有现行描述或实现。缺少可验证
  机制时不凭历史记忆重译，也不把旧法术与现行护符变形系统混为一谈。
- **Description corrections**: 无；六项均无当前英中描述。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-028 — Spell name review: Poison/Poisonous 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与毒素效果实现逐项复核
- **Scope**: 9 项含独立 `Poison` 或 `Poisonous` 词形的标题；5 项现行、
  4 项已移除兼容
- **Choice**: 8 项标题保留；`Spit Poison` 由“喷毒”重译为
  **“喷吐毒液”**，与其直接引用的同名能力及既有能力术语一致。
- **Series rule**: `Poison/Poisonous` 按语境译为“毒素／毒／淬毒”；
  法术标题若直接复用同名能力描述，应保持同一动作名称。
- **Rationale**: “喷吐毒液”准确表达怪物从口中喷出毒液，也避免法术标题
  与其 `<Spit Poison ability>` 描述目标使用两个译名。其余现行标题分别
  对应毒云、毒箭、点燃毒素和瞬时毒气；四项已移除兼容记录缺少当前
  描述或实现，暂沿用。
- **Description corrections**: `Ignite Poison` 的 poisoned creatures
  由误译的“有毒的生物”改为“中毒的生物”，并明确毒云与迷乱烟雾；
  `Poisonous Vapours` 补回只存在于施法当回合及任何毒素抗性即可免疫的
  机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
- **Affected decisions**: `Poisonous Cloud` 与 `Poison Arrow` 分别复用
  `D-C-015`、`D-C-025` 的未变化证据，不重复计入全量进度。

---

### D-C-029 — Spell name review: Dispel 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述、法术 metadata 与 zap 实现逐项复核
- **Scope**: 2 项含独立 `Dispel` 词形的现行标题，无已移除兼容成员
- **Choice**: 保留 `Dispel Undead → 驱散亡灵` 与
  `Dispel Undead Range → 远程驱散亡灵`。
- **Series rule**: 此处 `Dispel → 驱散` 表示破坏维系魔法造物的力量；
  不与表示把生物传送远离的 `Dispersal → 空间驱离` 混用。
- **Rationale**: 两项法术都以 `BEAM_DISPEL_UNDEAD` 扰乱维系亡灵形体
  的力量并自动命中；区别在于玩家版仅作用于相邻目标，怪物 Range 版射程
  为 4。“驱散亡灵”准确保留原名的魔法语义，“远程”也清楚标示版本差异。
- **Description corrections**: 将生硬的“干扰将亡灵的身体缚在一起的
  力量”改为“扰乱维系亡灵形体的力量”，并统一相邻目标表述。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-030 — Spell name review: Awaken 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与召唤／激活实现逐项复核
- **Scope**: 5 项以 `Awaken` 开头的标题；4 项现行、1 项已移除兼容
- **Choice**: `Awaken Forest → 唤醒森林`、`Awaken Vines → 唤醒藤蔓`、
  `Awaken Flesh → 唤醒血肉`、`Awaken Armour → 唤醒护甲` 与
  `Awaken Earth → 唤醒大地` 均保留。
- **Series rule**: 此系列稳定采用 `Awaken X → 唤醒X`。
- **Rationale**: 四项现行法术分别赋予树木攻击能力、使藤蔓破土抓取敌人、
  激活肉堆形成憎恶及从护甲记忆显现战斗回响；“唤醒”能自然覆盖使静物
  或潜在力量开始行动的共同语义。`Awaken Earth` 已移除且缺少当前机制，
  暂沿用。
- **Description corrections**: 无；四项现行中文描述与英文机制一致。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-031 — Spell name review: Maxwell's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与通道／空间位移实现逐项复核
- **Scope**: 2 项以 `Maxwell's` 开头的现行标题，无已移除兼容成员
- **Choice**: 保留 `Maxwell's Capacitive Coupling → 麦克斯韦之电容耦合`
  与 `Maxwell's Portable Piledriver → 麦克斯韦之便携打桩机`。
- **Series rule**: 人名 `Maxwell → 麦克斯韦`，法术所有格结构稳定采用
  “麦克斯韦之……”。
- **Rationale**: 两项标题均准确保留专名及电学／机械意象。电容耦合通过
  通道积累电荷并蒸发最近敌人；便携打桩机以空间压缩和骤然舒张把整列
  生物推向障碍物，标题的夸张机械比喻与实际效果相符。
- **Description corrections**: 为电容耦合补回启动需要可见目标、释放时
  可能选中另一个敌人的规则；完全重译仍误写为“召唤移动桩锤”的便携
  打桩机描述，恢复空间压缩、整列推进、碰撞目标及距离增伤机制。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-032 — Spell name review: Forge 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与锻造构装实现逐项复核
- **Scope**: 4 项以 `Forge` 开头的现行标题，无已移除兼容成员
- **Choice**: `Forge Lightning Spire → 锻造闪电尖塔`、
  `Forge Blazeheart Golem → 锻造炽心魔像`、
  `Forge Monarch Bomb → 锻造君主炸弹` 与
  `Forge Phalanx Beetle → 锻造方阵甲虫` 均保留。
- **Series rule**: 锻造术系列稳定采用 `Forge X → 锻造X`。
- **Rationale**: 四项都由施法者构建持续存在的机械或元素造物，而不是
  临时召来既存生物；“锻造”准确表达学派与创造动作。尖塔、炽心魔像、
  君主炸弹和方阵甲虫也分别对应实际生成物及其核心战术角色。
- **Description corrections**: 四项中文描述均按当前英文重译或补全；
  恢复闪电尖塔优先攻击最远敌人、炽心魔像的创造者依存与法术威力效果、
  君主炸弹的部署／追踪／再次施法引爆规则，以及方阵甲虫的护甲加成、
  啃咬、回归优先级和法术威力缩放。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-033 — Spell name review: Iskenderun's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与战斗法球／冲击实现逐项复核
- **Scope**: 2 项以 `Iskenderun's` 开头的现行标题，无已移除兼容成员
- **Choice**: `Iskenderun's Battlesphere` 由“伊斯肯德伦之战斗球”重译为
  **“伊斯肯德伦之战斗法球”**；保留
  `Iskenderun's Mystic Blast → 伊斯肯德伦之神秘冲击`。
- **Series rule**: 人名 `Iskenderun → 伊斯肯德伦`，所有格采用
  “伊斯肯德伦之……”；实体 `battlesphere` 统一译为“战斗法球”。
- **Rationale**: 运行时消息、怪物名和术语表均已使用“战斗法球”，旧标题
  “战斗球”既破坏实体一致性，也易被理解成普通球类。神秘冲击则准确保留
  原名意象，并不需要把范围击退机制塞入标题。
- **Description corrections**: 战斗法球描述恢复最重伤目标优先、必中齐射
  及创造者可安全穿透法球位置的规则；神秘冲击补回法术威力提高伤害和
  击退距离。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-034 — Spell name review: Vhi's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与冲锋、近战附伤及怪物施法实现逐项复核
- **Scope**: 2 项以 `Vhi's` 开头的现行标题，无已移除兼容成员
- **Choice**:
  - `Vhi's Electric Charge`：维之电荷 → **维之电击冲锋**
  - `Vhi's Electrolunge`：维之电冲 → **维之电击突进**
- **Series rule**: 人名 `Vhi → 维`，所有格采用“维之……”；`Electric
  Charge` 保留向敌人冲锋的动作义，`Electrolunge` 用“突进”保留
  lunge 的近身攻击义。
- **Rationale**: 玩家版会沿路径冲到附近敌人身边并发动高命中近战攻击，
  “电荷”把 `charge` 错解为静态电学名词，完全隐藏核心动作。怪物版采用
  同一位移攻击实现，但英文以 `lunge` 区分；“电冲”构词生硬且动作不清，
  “电击突进”既与玩家版形成系列，也保留原名差异。
- **Description corrections**: 玩家版把误译的“蓄力长度”改为“冲锋距离”；
  怪物版删除旧机制“化作穿透性闪电并传送”，恢复冲向敌人、高命中近战、
  法术威力附加电击伤害、穿过危险格与置换目的地生物的当前规则。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-035 — Spell name review: Cigotuvi's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与瘴气扩散实现逐项复核
- **Scope**: 1 项现行标题与 2 项已移除兼容标题
- **Choice**: 保留 `Cigotuvi's Putrefaction → 西格图维之腐烂`、
  `Cigotuvi's Degeneration → 西格图维之退化` 与
  `Cigotuvi's Embrace → 西格图维之拥抱`。
- **Series rule**: 人名 `Cigotuvi → 西格图维`，所有格采用
  “西格图维之……”；已移除兼容标题只按现存英语语义判断，不用现行法术
  机制反推。
- **Rationale**: “腐烂”准确概括加速伤口组织腐败并涌出瘴气的现行效果；
  “退化”和“拥抱”忠实对应两项已移除标题，缺乏当前描述与实现，不作
  推测性改名。
- **Description corrections**: 现行法术中文描述完全沿用旧版杀死目标后
  制造骷髅的机制。本批按当前英文与实现重译，恢复重伤活物目标限制、
  数回合瘴气扩散、减速与剧毒、施法者脚下不生成但并非免疫，以及暂时
  生命汲取会随法术威力减轻的规则。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-036 — Spell name review: Ozocubu's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与冰甲／视野制冷实现逐项复核
- **Scope**: 2 项以 `Ozocubu's` 开头的现行标题，无已移除兼容成员
- **Choice**: 保留 `Ozocubu's Armour → 奥佐库布之护甲` 与
  `Ozocubu's Refrigeration → 奥佐库布之制冷`。
- **Series rule**: 人名 `Ozocubu → 奥佐库布`，所有格采用
  “奥佐库布之……”；`Armour → 护甲`、`Refrigeration → 制冷`。
- **Rationale**: “护甲”准确概括厚冰提供护甲加成的自我防护；
  “制冷”保留将整片视野空气降至严寒的主动过程，也与单体“冰冻”等法术
  区分。标题无需枚举移动解除或相邻盟友减伤等二级规则。
- **Description corrections**: 无；两项中文描述均覆盖当前英文机制。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-037 — Spell name review: Gell's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、加沃特法术描述、重力铃鼓描述与两项重力实现逐项复核
- **Scope**: 2 项以 `Gell's` 开头的现行标题
- **Choice**: 保留 `Gell's Gavotte → 盖尔之加沃特` 与
  `Gell's Gravitas → 盖尔之重力`。
- **Series rule**: 人名 `Gell → 盖尔`，所有格采用“盖尔之……”；
  舞曲名 `Gavotte → 加沃特`，引力效果 `Gravitas → 重力`。
- **Rationale**: 加沃特本是舞曲名，能保留让全体生物随重力方向翻滚的
  舞蹈意象；“重力”直接对应铃鼓将怪物拉向中心并固定的效果，也保留
  `gravitas` 的重量感。两项无需改名。
- **Description corrections**: Gavotte 法术描述与当前英文一致；
  Gravitas 没有独立法术描述，其效果由重力铃鼓物品描述承载。该描述把
  `Evocations` 误译成“召唤术”，本批当时修正为“激活技能”；
  该历史选择后由 D-A-052 统一为“魔力释放”。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/items.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-038 — Spell name review: Borgnjor's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与完全治疗、最大生命损失及尸手束缚实现逐项复核
- **Scope**: 2 项以 `Borgnjor's` 开头的现行标题，无已移除兼容成员
- **Choice**: `Borgnjor's Revivification` 由“博格尼尔之复活”重译为
  **“博格尼尔之复苏”**；保留
  `Borgnjor's Vile Clutch → 博格尼尔之邪恶抓握`。
- **Series rule**: 人名 `Borgnjor → 博格尼尔`，所有格采用
  “博格尼尔之……”。
- **Rationale**: Revivification 只能由仍活着的施法者使用，效果是完全
  治疗并永久牺牲部分最大生命，不能使死者复活；“复活”会与真正的
  resurrection 机制混淆，“复苏”保留恢复生命力的原义而不制造死亡复生
  暗示。Vile Clutch 召出尸手抓住并持续束缚区域内敌人，现译准确。
- **Description corrections**: Revivification 将错误术语“法术力量”统一为
  “法术威力”；Vile Clutch 的区域、束缚与挣脱条件均已完整译出。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-039 — Spell name review: Alistair's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与醉酒／行走蒸馏器实现逐项复核
- **Scope**: 2 项以 `Alistair's` 开头的现行标题
- **Choice**: 保留 `Alistair's Intoxication → 阿利斯泰尔之醉` 与
  `Alistair's Walking Alembic → 阿利斯泰尔之行走蒸馏器`。
- **Series rule**: 人名 `Alistair → 阿利斯泰尔`，所有格采用
  “阿利斯泰尔之……”；`Intoxication → 醉`，`Alembic → 蒸馏器`。
- **Rationale**: “醉”简洁概括将脑组织转化为酒精并造成混乱的炼金效果；
  “行走蒸馏器”准确表现能近战、酿造药水并自行分发的移动炼金构装。
- **Description corrections**: Walking Alembic 描述完整。Intoxication
  原中文用复数代词“他们”承接单数施法者，容易误读为被接触的目标眩晕；
  本批明确为施法者成功接触其他心灵后会短暂眩晕。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-040 — Spell name review: Eringya's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与毒沼地形、鳄鱼攻击及拖拽实现逐项复核
- **Scope**: 2 项以 `Eringya's` 开头的现行标题，无已移除兼容成员
- **Choice**: 保留 `Eringya's Noxious Bog → 埃林吉亚之毒沼` 与
  `Eringya's Surprising Crocodile → 埃林吉亚之意外鳄鱼`。
- **Series rule**: 人名 `Eringya → 埃林吉亚`，所有格采用
  “埃林吉亚之……”；关联引文中的人名同步使用同一译法。
- **Rationale**: “毒沼”准确概括污泥造成的有毒沼泽地形；“意外鳄鱼”
  保留 `Surprising Crocodile` 刻意突兀、荒诞的标题语气，也符合鳄鱼从
  施法者脚下突然出现并发动攻击的机制。
- **Description corrections**: 鳄鱼法术旧中文只写“在目标附近召唤并攻击”，
  本批补全相邻目标、从施法者脚下随浑水出现、强化攻击、拖拽双方、安全
  下马及存续期间不可重施；关联引文“埃琳吉娅”统一为“埃林吉亚”。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `crawl-ref/source/dat/descript/zh/quotes.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-041 — Spell name review: Nazja's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与构装体修复／强化实现逐项复核
- **Scope**: 2 项以 `Nazja's` 开头的现行标题
- **Choice**: 保留 `Nazja's All-Purpose Tempering → 纳兹亚之通用淬炼`
  与 `Nazja's Percussive Tempering → 纳兹亚之冲击淬炼`。
- **Series rule**: 人名 `Nazja → 纳兹亚`，所有格采用“纳兹亚之……”；
  `Tempering → 淬炼`，`All-Purpose → 通用`，`Percussive → 冲击`。
- **Rationale**: 两项均以魔法锤修复并强化构装体，故“淬炼”准确；
  怪物版可影响任意附近构装体，适合“通用”，玩家版敲击时迸发伤害性
  冲击波，适合“冲击”。
- **Description corrections**: 两段中文仍描述旧版强化已装备武器或护甲。
  本批按当前英文与实现重译，恢复构装体目标、修复与攻击强化、邻近敌人
  冲击波伤害，以及强化消退前不可重复施放；并明确玩家版只作用于自身
  锻造术创造物，怪物版可作用于任意附近构装体。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-042 — Spell name review: Olgreb's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与持续毒害实现逐项复核
- **Scope**: 1 项以 `Olgreb's` 开头的现行标题
- **Choice**: 保留 `Olgreb's Toxic Radiance → 奥尔格雷布之毒辐射`。
- **Series rule**: `Olgreb → 奥尔格雷布`；`Toxic Radiance → 毒辐射`。
- **Rationale**: 法术使施法者持续向整个视野辐射毒能量，“毒辐射”准确
  同时表达毒属性、向外放射和持续范围效果。
- **Description corrections**: 机制内容完整；将“在法术持续时内持续”的
  重复病句润色为“在法术持续期间不断”，不改变语义。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-043 — Spell name review: Lehudib's 专名系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 511 项 spell inventory、当前英中描述与水晶投射物伤害实现逐项复核
- **Scope**: 1 项以 `Lehudib's` 开头的现行标题
- **Choice**: 保留 `Lehudib's Crystal Spear → 勒胡迪布之水晶矛`。
- **Series rule**: 人名 `Lehudib → 勒胡迪布`，所有格采用
  “勒胡迪布之……”；`Crystal Spear → 水晶矛`。
- **Rationale**: 该法术以短射程发射致命尖锐的水晶碎片，标题中的“水晶矛”
  同时保留材质、长尖投射物意象及原名强度，符合 8 级咒法／土系高伤害机制。
- **Description corrections**: 将“一个致命、锋利的水晶碎片”润色为
  “一枚致命而锋利的水晶碎片”，修正量词和连接，不改变机制。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-044 — Spell name review: 单成员专名批次 A

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: Yara、Leda、Lee、Martyr 各 1 项现行标题
- **Choice**: 保留 `Yara's Violent Unravelling → 亚拉之猛烈解构`、
  `Leda's Liquefaction → 勒达之液化`、`Lee's Rapid Deconstruction →
  李之快速解构` 与 `Martyr's Knell → 殉道者之丧钟`。
- **Rationale**: 四项分别准确对应撕裂附魔、液化地面、快速粉碎目标，
  以及殉道者灵魂死亡／转化的丧钟意象。
- **Description corrections**: Leda、Lee、Martyr 描述与英文一致；
  Yara 补足“相邻生物”中心词并统一非人称代词。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-045 — Spell name review: 单成员专名批次 B

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: Brom、Trog、Tukima、Sheza、Sentinel 各 1 项现行标题
- **Choice**: 保留“布罗姆之碾压巨石”“特洛格之手”“图基玛之舞”
  “谢扎之舞”“哨兵印记”。
- **Rationale**: 五项分别准确对应滚石碾压、神祇庇护、武器倒戈之舞、
  群体活化武器之舞，以及暴露目标位置的标记。
- **Description corrections**: 重译 Sentinel 的全层信标机制；Brom 恢复
  碾过死者、连锁推动、窄道磨损及碎裂条件并删除旧爆炸机制；Sheza 修正
  武器代词；Trog 能力说明补足“恢复效果”中心词。Tukima 描述完整。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `crawl-ref/source/dat/descript/zh/ability.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-046 — Spell name review: Hoarfrost 词根系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项含 `Hoarfrost` 的现行标题
- **Choice**: 保留 `Hoarfrost Cannonade → 白霜炮击` 与
  `Hoarfrost Bullet → 白霜弹`。
- **Series rule**: `Hoarfrost → 白霜`；`Cannonade → 炮击`；
  `Bullet → 弹`。
- **Rationale**: 两项属于同一冰霜火炮机制；“白霜”准确表达覆盖目标并
  减速的脆霜，“炮击”表达两座火炮持续齐射，“弹”对应火炮发射的单枚
  冰霜碎片。
- **Description corrections**: 重译 `Hoarfrost Cannonade` 中文描述，
  补回两座火炮、远程攻击、脆霜减速、逐发自耗及强化最终齐射。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-047 — Spell name review: Death's Door

- **Type**: C — Single-item ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: `Death's Door` 现行法术标题
- **Choice**: 保留 `Death's Door → 死亡之门`。
- **Rationale**: “死亡之门”准确保留英文习语的门槛意象，也与施法者将
  生命降至濒死值、短暂近乎免疫伤害、结束后暂时不能重施的机制一致。
- **Description corrections**: 修正施法者代词指代和亡灵限制末句的
  中文语法，不改变机制含义。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-048 — Spell name review: Freeze/Freezing/Frozen 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 4 项现行法术及 1 项已移除兼容标题
- **Choice**: 将 `Freezing Gust → 冰冻狂风` 重译为“冰冻阵风”；保留
  `Freeze → 冰冻`、`Flash Freeze → 急冻`、
  `Frozen Ramparts → 冰冻壁垒` 与 `Freezing Aura → 冰封灵气`。
- **Series rule**: Freeze 词形按实际语法和机制译为“冰冻／急冻／冰封”；
  `Gust → 阵风`，不得夸大为“狂风”。
- **Rationale**: “阵风”准确对应 gust 的短促气流，并与穿透性寒气束机制
  一致；其余标题分别准确表达直接冻结、瞬发急冻、覆冰墙壁和已移除灵气。
- **Description corrections**: 重译 `Freezing Gust` 的穿透寒气与沿途
  留云机制；删除 `Flash Freeze` 对已冻结目标“没有影响”的过时说法。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-049 — Spell name review: Acid/Corrosive 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项以酸液或腐蚀为核心的现行法术标题
- **Choice**: 保留 `Spit Acid → 喷吐酸液`、`Acid Ball → 酸液球` 与
  `Corrosive Bolt → 腐蚀箭`。
- **Series rule**: `Acid → 酸液` 表达攻击物质；`Corrosive → 腐蚀`
  表达性质或附加效果，不强制合并为单一汉字词根。
- **Rationale**: 两项 Acid 标题分别准确表达喷吐动作和爆炸球状投射物；
  “腐蚀箭”则准确表达穿透酸液束造成的腐蚀效果，且已在 Bolt 批次完成
  机制审阅。
- **Description corrections**: 无；两项新增审阅法术的中英文描述一致。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-050 — Spell name review: Frost/Rime/Chill 寒冷术语批次

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: `Creeping Frost`、`Rebounding Chill`、`Rimeblight` 与
  `Splinterfrost Shell` 四项现行标题
- **Choice**: 将 `Rebounding Chill → 弹跳寒冷` 重译为“弹跳寒流”；
  保留“蔓延冰霜”“霜疫”与“碎霜之壳”。
- **Series rule**: `frost → 冰霜／霜`、`rime → 霜`；
  投射性 `chill → 寒流`。
- **Rationale**: “寒流”能作为反弹穿透束的具体实体，避免“弹跳寒冷”的
  抽象搭配；其余三项分别准确表达沿墙蔓延冻气、致命霜冻瘟疫和会碎裂
  发射冰片的冰壳。
- **Description corrections**: 重译 `Rebounding Chill` 的穿透、沿墙
  反弹与双次命中机制；重译 `Splinterfrost Shell` 的半圆屏障、推开生物、
  墙段反击和远离融化机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-051 — Spell name review: Permafrost Eruption

- **Type**: C — Single-item ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: `Permafrost Eruption` 现行法术标题
- **Choice**: 保留 `Permafrost Eruption → 永冻爆发`。
- **Rationale**: “永冻”准确表达潜藏于大地的 ancient cold，
  “爆发”同时概括严寒喷涌与落石轰击；无需把自动选取敌人密集处写入标题。
- **Description corrections**: 重译中文描述，补回落石必中、寒冷无视护甲、
  邻近目标、自动选择敌人密集处及不在施法者身旁爆发。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-052 — Spell name review: Lightning/Electricity/Thunder 元素系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 10 项标题含 `Lightning`、`Electric/Electrical/Electricity`
  或 `Thunder` 的法术；4 项新增审阅，6 项复用既有证据
- **Choice**: 保留全部现行中文标题及已移除的“雷霆之环”兼容标题。
- **Series rule**: 依构词分别采用“闪电／电击／电光／雷霆”，不机械
  统一；标题需保留投射物、连锁、召唤或环形等核心形态。
- **Rationale**: “召唤球形闪电”“连锁闪电”“电光球”分别准确表达
  追敌爆炸实体、逐目标连锁电弧和命中爆炸的电能球；“雷霆之环”缺少
  当前机制证据，保留兼容译名。其余六项已经由 Bolt、Call、Forge、
  Breath、Vhi 或单词标题批次确认。
- **Description corrections**: 修正 `Chain Lightning` 旧版“不断弹跳直至
  接地”机制；修正 `Conjure Ball Lightning` 球状闪电的代词。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-053 — Spell name review: Glaciate/Iceblast/Hailstorm 寒冷术语批次

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: `Glaciate`、`Iceblast` 与 `Hailstorm` 三项现行标题
- **Choice**: 将 `Glaciate → 冰川` 重译为“冰封”；保留
  `Iceblast → 冰爆` 与 `Hailstorm → 冰雹风暴`。
- **Rationale**: `Glaciate` 是使目标覆冰、冻结的动词，而“冰川”仅表示
  地貌名词；“冰封”准确对应锥形寒冰冲击造成的减速与冰块化。另两项
  分别准确表达撞击爆炸的冰块和环形冰雹风暴。
- **Description corrections**: 重译并润色三项中文描述，修正缺失中心词、
  风暴眼邻接范围、冰块数量及寒冷抗性措辞，不改变机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-054 — Spell name review: Fireball 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Fireball → 火球`、`Ghostly Fireball → 幽灵火球`
  与 `Delayed Fireball → 延迟火球`。
- **Series rule**: `Fireball → 火球`；复合标题保留幽灵性质或延迟方式。
- **Rationale**: 普通火球是爆炸火焰球；幽灵火球虽造成负能量而非火焰，
  但“幽灵”保留原名的死灵意象并与普通火球区分；已移除标题无当前机制
  证据，不用历史印象反推重译。
- **Description corrections**: 修正 `Ghostly Fireball` 中文病句，并补明
  其只会使爆炸范围内的活物衰竭。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-055 — Spell name review: Death 独立词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 标题含独立 `Death` 的 3 项现行法术，不含已审阅的
  `Death's Door`
- **Choice**: 保留 `Death Channel → 死亡通道`、
  `Death Rattle → 死亡之响`、`Kiss of Death → 死亡之吻`。
- **Rationale**: 三项分别保留持续引导死亡力量、垂死喘响与死亡之吻的
  原名意象，能与幽魂留存、瘴气吐息和双方生命代价机制对应。
- **Description corrections**: 修正 `Death Channel` 对 living、demonic、
  holy 与 spectres 的错误翻译；润色 `Kiss of Death` 的机械直译和代词。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-056 — Spell name review: Teleport 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 2 项已移除兼容标题
- **Choice**: 将 `Control Teleport → 传送控制` 修正为“控制传送”；
  保留 `Teleport Other → 传送他人` 与 `Teleport Self → 自我传送`。
- **Series rule**: `Teleport → 传送`；受事者后置，控制动作前置。
- **Rationale**: “传送他人”和“自我传送”正确表达对象；“传送控制”
  是英语词序倒装，“控制传送”才是自然的动宾结构。
- **Description corrections**: 重译 `Teleport Other`，补回尝试判定、
  短暂延迟和将目标送出施法者视野三项机制。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-057 — Spell name review: Control 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项已移除兼容标题；1 项复用 Teleport 批次，2 项新增
- **Choice**: 将 `Control Undead → 亡灵控制` 修正为“控制亡灵”；
  保留 `Control Winds → 控风术` 与已审阅的“控制传送”。
- **Series rule**: `Control + object` 采用动宾结构；可在自然且无歧义时
  缩写为“控X术”。
- **Rationale**: “亡灵控制”是英语词序移植，“控制亡灵”才明确表达
  动作和对象；“控风术”已经是自然、明确的同义压缩。
- **Description corrections**: 无；三项均无当前描述或实现。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-058 — Spell name review: Fire Storm 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Fire Storm → 火焰风暴` 与
  `Chant Fire Storm → 咏唱火焰风暴`。
- **Series rule**: `Fire Storm → 火焰风暴`；仪式动作 `Chant → 咏唱`。
- **Rationale**: 现行法术是 9 级咒法／火焰法术，在指定目标处制造大范围
  火焰风暴并留下短暂火旋涡，“火焰风暴”忠实且与宏大强度相称。
  已移除标题完整保留咏唱动作和基础法术名，无需重译。
- **Description corrections**: 将 `Fire Storm` 末句调整为自然中文，
  明确一半伤害无视火焰抗性，不改变机制。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-059 — Spell name review: Haste 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Haste → 加速`、`Haste Other → 加速他人`、
  `Haste Plants → 加速植物`。
- **Series rule**: `Haste → 加速`；受事者后置。
- **Rationale**: 三项标题分别准确表达提高施法者、附近盟友或植物的行动
  速度；现行两项描述与英文一致。
- **Description corrections**: 无。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-060 — Spell name review: Invisibility 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术
- **Choice**: 将 `Invisibility Other → 隐身他人` 重译为“使他人隐形”；
  保留 `Invisibility → 隐身术`。
- **Series rule**: 状态采用“隐形”；对他人施加时用显式使役结构。
- **Rationale**: “隐身他人”把不及物的“隐身”机械用作及物动词；
  “使他人隐形”明确受事者和结果。自身法术“隐身术”自然明确。
- **Description corrections**: 无；两项中英文描述一致。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-061 — Spell name review: Abjuration 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Abjuration → 驱逐术` 与
  `Aura of Abjuration → 驱逐灵气`。
- **Series rule**: `Abjuration → 驱逐`，表示削减敌对召唤物存续时间。
- **Rationale**: “驱逐”准确表达让召唤生物提前离场，而不误示直接伤害
  或普通击退；灵气兼容标题沿用同一词根。
- **Description corrections**: 润色 Abjuration 中文描述，删除冗余量词并
  明确作用于所有附近敌对召唤生物。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-062 — Spell name review: Infusion 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项已移除兼容标题
- **Choice**: 保留 `Ephemeral Infusion → 短暂灌注`、
  `Infusion → 灌注术`、`Lethal Infusion → 致命灌注`。
- **Series rule**: `Infusion → 灌注`；修饰语前置，单独成名时可加“术”。
- **Rationale**: 三项中文结构自然且词根一致；由于没有当前描述或实现，
  不依据历史印象扩写机制或改名。
- **Description corrections**: 无。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-063 — Spell name review: Song 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Siren Song → 塞壬之歌`、`Avatar Song → 化身之歌`
  与 `Song of Shielding → 护盾之歌`。
- **Series rule**: `Song → 歌`；所属实体或作用采用“X之歌”。
- **Rationale**: 三项分别准确保留塞壬、化身和护盾意象；现行两项标题
  不需展开意志抵抗、移动限制、眩晕或召来溺魂等后续效果。
- **Description corrections**: 无；现行中英文描述一致。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-064 — Spell name review: Animate 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Animate Dead → 操纵死尸`；将
  `Animate Skeleton → 召唤骷髅`修正为“操纵骷髅”。
- **Series rule**: 此死灵法术系列统一采用 `Animate → 操纵`，不得与
  `Summon → 召唤`混用。
- **Rationale**: 现行法术使施法者杀死的活物化作丧尸复起，“操纵死尸”
  保留驱使尸体行动的死灵意象；兼容标题原译把 Animate 误作 Summon，
  “操纵骷髅”忠实保留动作和对象，并恢复系列一致性。
- **Description corrections**: 将“复活成丧尸／复活怪物”改为“化作丧尸
  复起”，避免误示真正复生，同时保留概率、持续时间、重施和离层规则。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-065 — Spell name review: Shot 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项现行怪物法术
- **Choice**: 保留 `Crystallising Shot → 结晶射击`、
  `Harpoon Shot → 鱼叉射击` 与 `Iron Shot → 铁弹`。
- **Series rule**: `shot` 须按标题中的实际指称判断；表示射击动作时采用
  “射击”，表示所发射的重型弹体时可采用“弹”，不作机械统一。
- **Rationale**: 前两项标题突出结晶化和鱼叉拉拽攻击，`Iron Shot`
  则直接指巨大沉重的金属弹体；三项均符合描述和实现。
- **Description corrections**: 重译 `Crystallising Shot` 中文描述，
  移除旧版寒冷伤害与冰霜路障机制，恢复水晶碎片及全伤害脆化效果。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-066 — Spell name review: Hurl 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项现行法术
- **Choice**: 将 `Hurl Damnation` 从“投掷诅咒”改为“投掷天谴”；
  保留 `Hurl Sludge → 投掷污泥` 与
  `Hurl Torchlight → 投掷火炬之光`。
- **Series rule**: `Hurl → 投掷`；伤害机制 `Damnation → 天谴`，
  不得与 `curse → 诅咒` 混同。
- **Rationale**: 三项标题均描述掷出相应能量或物质；Damnation
  明确是无视常规防护的专门伤害机制，而非诅咒状态。
- **Description corrections**: 修正共用能力描述中的“天遣”错字、
  相邻范围、护甲术语、伊莱德莱姆努尔译名及不自然的生物类别表述。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/ability.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-067 — Spell name review: Launch 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 3 项现行法术
- **Choice**: 保留 `Launch Sporangium → 发射孢子囊`、
  `Launch Clockwork Bee → 发射发条蜜蜂` 与
  `Launch Bomblet → 发射小型炸弹`。
- **2026-12-10 trunk A 档复核（P1-A13）**：按实际投送实体名，将后二者
  对齐为“发射发条蜂”和“发射小型爆弹”。系列动词仍为“发射”。
- **Series rule**: 对实体进行投送时，`Launch → 发射`。
- **Rationale**: 三项均实际把孢子囊、机械蜜蜂或小型炸弹送向战场。
- **Description corrections**: 重译 `Launch Bomblet` 的现行部署机制；
  修正 `Launch Sporangium` 将原生质体间距误写为孢子囊间距的问题。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-068 — Spell name review: Blast 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术及 1 项已移除兼容标题；已在专名系列审阅的
  `Iskenderun's Mystic Blast` 不重复计数
- **Choice**: 保留 `Wind Blast → 风击`、`Fortress Blast → 堡垒冲击`
  与 `Silver Blast → 白银冲击`。
- **Series rule**: `blast` 按介质和表现可译为“击”或“冲击”，不机械统一。
- **Rationale**: “风击”简洁表达强风冲击，“堡垒冲击”保留以自身坚固程度
  蓄积动能波的意象；已移除标题缺乏现行机制证据，暂沿用“白银冲击”。
- **Description corrections**: 重译 `Fortress Blast`，恢复蓄力、固定、
  被位移取消、法术威力影响蓄力速度及护甲值决定伤害等现行机制。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-069 — Spell name review: Blade 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 2 项已移除兼容标题
- **Choice**: 保留 `Rending Blade → 撕裂之刃`、
  `Sure Blade → 精准之刃` 与 `Blade Hands → 利刃之手`。
- **Series rule**: 武器或肢体刃化语境中的 `blade → 刃`。
- **Rationale**: 三项分别准确表达来回撕裂的能量刃、精准之刃和手部刃化。
- **Description corrections**: 重译 `Rending Blade`，补全来回攻击附近敌人、
  无法抵抗、封存全部剩余法力、结束返还及每点法力增伤。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-070 — Spell name review: Destruction 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 4 项现行法术
- **Choice**: 将 `Major Destruction` 从“大型毁灭”改为“强力毁灭”；
  保留 `Orb of Destruction → 毁灭法球`、
  `Legendary Destruction → 传奇毁灭` 与
  `Unleash Destruction → 释放毁灭`。
- **Series rule**: `Destruction → 毁灭`；强度级别 `major → 强力`，
  不误译成物理尺寸“大型”。
- **Rationale**: 四项均表示高破坏力魔法；“强力毁灭”准确反映随机有害
  射束或爆炸的等级，避免暗示效果范围或实体尺寸。
- **Description corrections**: 无；中英文描述一致。同步术语表中
  `Orb of Destruction` 的旧记录“毁灭之球”为实际标题“毁灭法球”。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-071 — Spell name review: Warp 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Warp Space → 扭曲空间`、`Warp Body → 扭曲身体`
  与 `Warp Weapon → 扭曲武器`。
- **Series rule**: 表示异常改变空间、身体或武器性质时，`Warp → 扭曲`。
- **Rationale**: 三项名称均准确指向被扭曲的对象，不承诺具体后续效果。
- **Description corrections**: 重译两项现行描述，恢复 `Warp Body` 的目标、
  伤害、短暂变异和玻璃化替代，以及 `Warp Space` 的范围伤害与短距闪现。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-072 — Spell name review: Might/Other 目标系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 5 项现行法术（4 项 `Other` 后缀及基础 `Might`）
- **Choice**: 保留 `Might → 强壮`、`Might Other → 强壮他人`、
  `Heal Other → 治愈他人`、`Berserk Other → 狂暴他人` 与
  `Regenerate Other → 再生他人`。
- **Series rule**: `X Other` 作为对他人施加 X 效果的紧凑标题时采用
  “X他人”；法术显示标题 `Might → 强壮` 与状态机制域“强效”分开。
- **Rationale**: 五项均清楚表达施法者自身或他人作为效果目标，且与
  “加速他人”“使他人隐形”等已审阅标题的紧凑命名方式相容。
- **Description corrections**: 修正 `Might` 两项的中文病句，
  `Heal Other` 与 `Berserk Other` 的目标、语序和伤害术语，并补回
  `Regenerate Other` 恢复量与目标最大生命值成正比的规则。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-073 — Spell name review: Vortex 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Polar Vortex → 极地漩涡`；将已移除的
  `Vortex` 从“涡流”统一为“漩涡”。
- **Series rule**: 法术标题中的 `Vortex → 漩涡`。
- **Rationale**: “漩涡”准确表达围绕中心旋转并卷动生物的结构，
  且使基础兼容标题与现行极地漩涡保持一致。
- **Description corrections**: 修正 `Polar Vortex` 缺失中心语的病句，
  明确寒冷抗性最多减免一半伤害及长距离传送后无法跟随。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-074 — Spell name review: Strike 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术
- **Choice**: 保留 `Momentum Strike → 动量打击` 与
  `Resonance Strike → 共鸣打击`。
- **Series rule**: 直接攻击语境中的 `Strike → 打击`。
- **Rationale**: 前者以未来移动动量换取攻击，后者借附近造物共鸣增强；
  修饰词和“打击”均准确反映机制。
- **Description corrections**: 无；中英文描述一致。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-075 — Spell name review: Sacrifice 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Ghostly Sacrifice → 幽灵献祭` 与
  `Sacrifice → 献祭`。
- **Series rule**: 以生物或其本质作为不可逆代价时，
  `Sacrifice → 献祭`。
- **Rationale**: 现行法术会吞噬友方以制造负能量爆发，“献祭”准确体现
  代价；“幽灵”保留其负能量与鬼魅意象。
- **Description corrections**: 重译 `Ghostly Sacrifice`，将误译的
  “行动力”恢复为活力精华，并明确活物或造物都会被吞噬并彻底抹除。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-076 — Spell name review: Regeneration 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Mass Regeneration → 群体再生` 与 inventory 实际使用的
  `Regeneration → 再生`；同步术语表旧记录“快速再生”。
- **Series rule**: `Regeneration → 再生`；范围修饰 `Mass → 群体`。
- **Rationale**: “群体再生”准确表示对附近所有友方怪物施加再生，
  基础标题“再生”简洁且与系列词根一致。
- **Description corrections**: 修正 `Mass Regeneration` 错误包含施法者，
  并补回每个目标的恢复量与其最大生命值成正比。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-077 — Spell name review: Recall 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Word of Recall → 召回之言` 与 `Recall → 召回术`。
- **Series rule**: `Recall → 召回`；咒言结构 `Word of X → X之言`。
- **Rationale**: 现行法术通过咒言延时召回同层盟友，名称准确；
  基础兼容标题语义明确。
- **Description corrections**: 无；现行中英文描述一致。
- **Affected files**:
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-078 — Spell name review: Phantom 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术
- **Choice**: 保留 `Phantom Mirror → 幻影镜` 与
  `Phantom Blitz → 幻影突击`。
- **Series rule**: 由原体生成的短暂复制体采用 `Phantom → 幻影`。
- **Rationale**: 前者以镜面复制怪物，后者发射施法者的幻影复制体；
  “幻影”准确表示近似原体但短暂存在的复制物。
- **Description corrections**: 重译 `Phantom Blitz`，移除旧版“施法者化为
  幻影冲刺”机制，恢复编织、发射复制体及复制施法者战斗能力；修复
  `Phantom Mirror` 漏掉“几乎”限定的问题。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-079 — Spell name review: Missiles 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 1 项现行法术及 1 项已移除兼容标题
- **Choice**: 保留 `Deflect Missiles → 偏转飞弹` 与
  `Old Deflect Missiles → 旧版偏转飞弹`。
- **Series rule**: 防御性改变投射物轨迹时，
  `Deflect Missiles → 偏转飞弹`。
- **Rationale**: 名称准确概括排斥力场使各类投射物偏离目标的效果；
  兼容标题明确标示旧版。
- **Description corrections**: 重译现行描述，移除旧版单目标/穿透攻击差异，
  恢复所有投射物及无法行动时仍有效的规则。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-080 — Spell name review: Healing 强度系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术
- **Choice**: 保留 `Minor Healing → 小型治疗` 与
  `Major Healing → 大型治疗`。
- **Series rule**: `Healing → 治疗`；强度递进采用
  `Minor → 小型`、`Major → 大型`。
- **Rationale**: 两项分别为 2 级和 6 级自我治疗法术，名称准确保留原文
  的少量/大量强度差异，且不会误示额外目标或效果。
- **Description corrections**: 修正两项中文将 `small/large amount`
  误写成“小部分/大部分创伤”的比例语义，恢复身体伤害和治疗量信息。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-081 — Spell name review: Injury 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行怪物法术
- **Choice**: 保留 `Injury Mirror → 伤害反射`；将
  `Injury Bond → 伤害链接` 微调为“伤害联结”。
- **Series rule**: `Mirror → 反射` 表示把所受伤害反馈给攻击者；
  `Bond → 联结` 表示施法者与盟友建立关系并分担伤害。
- **Rationale**: “伤害反射”准确概括触发条件和反馈目标；`Bond` 及描述
  中的 `Binds` 都强调关系，“联结”比技术语感较强的“链接”更自然。
- **Description corrections**: 重译 `Injury Bond` 中文描述，明确盟友
  所受伤害减半，而施法者承受被阻止伤害的一半。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-082 — Spell name review: Ensnare 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行怪物法术
- **Choice**: 保留 `Ensnare → 束缚` 与
  `Greater Ensnare → 强力束缚`。
- **Series rule**: `Ensnare → 束缚`；`Greater → 强力` 表示命中增强及
  额外区域控制，而非目标的防御属性削弱。
- **Rationale**: 两项都以蛛网困住目标为核心；Greater 版提高命中并在
  目标附近散布额外短时蛛网，现有标题准确表达同源的强化版本。
- **Description corrections**: 重译 `Greater Ensnare` 中文描述，删除
  已不存在的“大幅降低闪避和格挡”，补回附近散布短时蛛网。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-083 — Spell name review: Malign 词形系列

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 2 项现行法术
- **Choice**: 保留 `Malign Gateway → 邪恶传送门` 与
  `Malign Offering → 邪恶献祭`。
- **Series rule**: `Malign → 邪恶`；实体与行为分别采用
  `Gateway → 传送门`、`Offering → 献祭`。
- **Rationale**: Gateway 具有不洁、混沌属性并开启污秽异界传送门；
  Offering 以死灵术汲取敌人生命来治疗盟友，“邪恶”准确保留两项原名
  的负面道德色彩和系列辨识。
- **Description corrections**: 补回 `Malign Gateway` 描述中未知异界及
  传送门自我维系的限定；`Malign Offering` 描述无需修改。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-084 — Spell name review: 成对词根批次

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 23 项现行或已移除兼容法术；覆盖 Spells、Magic、Holy、
  Hellfire、Golubria、Fulsome、Forceful、Drain、Corrupt、Beckoning、
  Arms 与 Agony 成对词根，Malign 由 D-C-083 独立覆盖
- **Choice**: 将 `Beckoning Gale → 召唤强风` 重译为“招引之风”，
  `Lesser Beckoning → 次级召唤` 重译为“次级招引”，
  `Drain Life → 吸取生命` 微调为“汲取生命”；其余 20 项保留。
- **Series rule**: `Beckoning → 招引` 表示把现有目标拉近，不使用会误示
  生成实体的“召唤”；`Drain → 汲取` 用于生命或魔力的抽离机制；
  同形词须按 `Arms` 的战友/武器等具体语义分别处理。
- **Rationale**: 三项改名修复机制误示或同词根不一致；其余现行标题均能
  概括实际效果，已移除兼容标题在缺少当前实现时不作推测性重译。
- **Description corrections**: 修正 Curse of Agony 的逐次触发、
  Sap Magic 的施法后封锁、Diminish Spells 的单目标与非固定减半语义、
  Hellfire Mortar 的裂隙移动机制、Hellfire Court 的并列关系及
  Forceful Invitation 语序；润色 Conjure Living Spells 自行施放表述。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-085 — Spell name review: 独立批次 A1

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: inventory 差集顺序前 20 项现行独立法术
- **Choice**: 20 项标题全部保留。
- **Rationale**: 每项标题均准确概括其目标、状态、投射物或核心动作；
  `Smiting → 惩击`、`Vampiric Draining → 吸血术` 等采用自然中文，
  不为机械词根一致性牺牲可读性。
- **Description corrections**: 修正 Apportation 的远距物品、
  Volatile Blastmotes 的击退、Arcjolt 的连锁与半护甲无视、
  Smiting 的指定目标、Charm 的冒险者例外，以及 Pain 虚构的施法者反噬。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/decisions.md`

---

### D-C-086 — Spell name review: 独立批次 A2

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: inventory 差集顺序第 21–40 项现行独立法术
- **Choice**: 将 `Metabolic Englaciation → 深度冻结` 重译为“代谢冻结”，
  `Corona → 怪异发光球` 重译为“光晕”；其余 18 项保留。
- **Rationale**: 前者直接降低周围生物代谢，后者是环绕并勾勒目标轮廓的
  光晕；旧译分别遗漏核心限定和误示实体投射物。
- **Description corrections**: 修正 Shock、Mindburst、Symbol of
  Torment、Siphon Essence、Passwall、Silence、Static Discharge、
  Sculpt Simulacrum 与 Monstrous Menagerie 的机制或术语偏差。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-087 — Spell name review: 独立批次 A3

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: inventory 差集顺序第 41–60 项现行独立法术
- **Choice**: 将 `Primal Wave → 原始波浪` 重译为“原初浪潮”；
  将 `Woodweal → 木质愈合` 重译为“林木疗愈”；其余 18 项保留。
- **Rationale**: Primal 表示原初力量，Wave 的实际表现是可击退目标并留下
  浅水的激流；“原初浪潮”比生硬的“原始波浪”更符合强度与语体。
  Woodweal 借相邻树木的叶与树皮活力治疗，“木质愈合”像在描述木材
  本身愈合，“林木疗愈”能明确力量来源和治疗效果。
- **Description corrections**: 修正 Fulminant Prism、Primal Wave、
  Vanquished Vanguard、Sticks to Snakes、Malmutate、Gloom 与
  Dimension Anchor 的机制、目标类别或位面术语。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-088 — Spell name review: 独立批次 A4

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: inventory 差集顺序第 61–80 项现行独立法术
- **Choice**: 将 `Mourning Wail → 哀悼嚎哭` 重译为“哀恸之嚎”；
  其余 19 项保留。
- **Rationale**: Mourning Wail 吐出遗忘的悲恸并留下负能量云，
  “哀悼嚎哭”构词生硬，“哀恸之嚎”更自然地保留情绪和发声意象。
  `Rebounding Blaze → 弹跳烈焰` 与已裁定的
  `Rebounding Chill → 弹跳寒流` 保持同机制词根一致。
- **Description corrections**: 修正 Plane Rend 的召唤分支和强度、
  Rebounding Blaze 的穿透反弹机制、Sign of Ruin 的群体目标与附加状态，
  并补正 Spellspark Servitor、Spit Lava、Seal Doors、Corrupting Pulse。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-089 — Spell name review: 独立批次 B1

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: A4 之后的 10 项现行独立法术
- **Choice**: 将 `Bind Souls → 绑定灵魂` 重译为“束缚灵魂”；
  其余 9 项保留。
- **Rationale**: “绑定”带有界面与技术语感；法术实际束缚附近活物的
  灵魂，使其死后化为拟像，“束缚灵魂”自然且准确。
- **Description corrections**: Fleetfoot 补回风力来源并明确移动加速；
  Bind Souls 补回“其他附近活物”与死后拟像条件。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-090 — Spell name review: 独立批次 B2

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: B1 之后的 30 项现行独立法术
- **Choice**: 将 `Fastroot → 快速扎根` 重译为“速生根须”，
  `Flashing Balestra → 闪光弩击` 重译为“闪跃突刺”；其余 28 项保留。
- **Rationale**: Fastroot 向受害者射出会快速生长的树根，不是施法者
  自身扎根；balestra 是击剑中的前跃接突刺，且当前效果是军械库灵魂
  跃出持械攻击，并非发射弩箭。
- **Description corrections**: 修正 Grasping Roots、Sporulate、
  Starburst、Manifold Assault、Enfeeble、Divine Armament、
  Magnavolt、Seismic Stomp、Flashing Balestra 与 Grave Claw。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-091 — Spell name review: 独立终批 B3

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-25
- **Scope**: 最后 51 项；16 项现行、2 项内部占位、2 项描述虚拟记录、
  31 项已移除兼容
- **Choice**: 将 `Ravenous Swarm → 贪婪虫群` 重译为“饥渴蝠群”；
  其余 50 项保留或在无当前机制时暂沿用。
- **2026-12-10 trunk A 档复核（P1-A13）**：`Diamond Sawblades` 的法术标题
  改为“钻石锯刃”，与该法术生成的锯刃同名。
- **B1 单项复核（D-C-132）**：`Ostracise` 改为“隔绝神恩”，状态灯为
  “神恩隔绝”。本批其余条目沿用各自复核结论。
- **Rationale**: Ravenous Swarm 实际释放吸血蝙蝠，旧译“虫群”误示
  生物类别；“饥渴蝠群”同时恢复 ravenous 与 bats 的效果语义。
  已移除兼容标题没有当前实现，不作推测性改名。
- **Description corrections**: 修正 Kinetic Grapnel、Diamond Sawblades、
  Shred、Magma Barrage、Vex、Dominate Undead、Detonation Catalyst、
  Sphinx Sisters、Ill Omen、Ostracise、Pyrrhic Recollection、
  Sleetstrike 与 Landbreaker。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-092 — Monster full-inventory review

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-07-26
- **Scope**: 795 个具体 `monster_type` 身份；671 个现行定义、124 个
  仅保留枚举兼容的身份
- **Choice**: 保留 560 项现行译文；修正 13 个现行显示名，其中 4 项
  同时重译描述；另重译 98 项描述。124 个无现行定义或显示消费者的兼容
  身份不作推测性翻译，记为 `defer implementation`。
- **Name corrections**: `jelly → 果冻怪`、`death cob → 死亡玉米棒`、
  `yaktaur → 牦牛人马`、`yaktaur captain → 牦牛人马头领`、
  `player ghost → 玩家鬼魂`、`faun → 牧神`、
  `revenant soulmonger → 贩魂归来者`、`soul wisp → 灵魂微光`、
  `kobold geomancer → 狗头人大地术士`、
  `searing wretch → 灼炎苦尸`、`malarious merfolk avatar → 疟病人鱼化身`
  与 `sickly merfolk siren → 病弱人鱼塞壬`，以及民俗实体
  `chonchon → 飞头妖`。
- **Rationale**: 名称以现行术语表、genus/species 和实体描述共同裁定；
  描述必须保留英文中的生命值、距离减伤、死亡触发、抗魔、法术强化、
  位移和状态效果等玩家可见机制。兼容枚举与当前 SourceDB 同名不能证明
  存在现行怪物消费者。
- **Evidence**: `docs/monster-review-plan.md` 与
  `docs/monster-review-results.md`；完整原始字段由
  `.claude/scripts/monster_name_ssot.py --inventory-output` 确定性重建。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/monsters.txt`
  - `docs/monster-review-plan.md`
  - `docs/monster-review-results.md`
  - `.claude/scripts/monster_name_ssot.py`
  - `.claude/scripts/tests/test_monster_name_ssot.py`
  - `docs/decisions.md`

---

### D-B-008 — Descript ZH 必须与 EN 保持机制一致

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 17][legacy-17]
- **Choice**: ZH descriptions (descript/zh/) must not add, remove, or alter game
  mechanics described in the corresponding EN entry.
- **Rejected**: Fabricating mechanics in translation (e.g., adding healing effects,
  knockback, god associations, or stealth penalties not present in EN)
- **Rationale**: Translation must preserve the player's mechanical understanding
  of the game. Fabricated mechanics mislead players and violate the
  translator's responsibility to faithfully represent the source material.
- **Scope**: All `dat/descript/zh/*.txt` files
- **Verification**: `check_consistency.sh --descript` catches key mismatches;
  content parity requires periodic manual EN/ZH sampling.
- **Tracking issue**: [legacy issue 17][legacy-17]

---

### D-B-009 — @keyword@ 引用完整性

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 18][legacy-18]
- **Choice**: Every @keyword@ referenced in a ZH database file must have a
  corresponding definition in either the same ZH file or the EN fallback.
  Prefix conventions (e.g., `@_graffiti_xxx_@`) must match exactly.
- **Rejected**: Broken @keyword@ references that silently fail at runtime
- **Rationale**: @keyword@ references are resolved at display time. A missing
  definition produces blank output or raw `@_key_@` text — both are
  user-visible bugs. Prefix mismatches (e.g., `@_hailed_god_@` missing
  the `graffiti_` prefix) are a known failure mode ([legacy issue 19][legacy-19]).
- **Scope**: All `dat/database/zh/*.txt` files
- **Verification**: `check_consistency.sh --database --keywords`
- **Tracking issue**: [legacy issue 18][legacy-18]

---

### D-B-010 — EN 内容变更时需要 ZH 重新审查

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-27
- **Source**: [legacy issue 17][legacy-17] + [legacy issue 18][legacy-18]
- **Choice**: When EN database/descript entries are modified (content change, not
  just formatting), the corresponding ZH entries must be flagged for review.
- **Rejected**: ZH entries silently drifting out of sync with updated EN content
- **Rationale**: Entry count mismatch >10% is a strong signal that ZH has not
  been updated to match EN content changes. Version drift is most common in
  `gods.txt`, `mutations.txt`, `ability.txt` — files tied to game mechanics
  that evolve across versions.
- **Scope**: All `dat/descript/zh/*.txt` and `dat/database/zh/*.txt`
- **Verification**: `check_consistency.sh --stale`
- **Tracking issue**: [legacy issue 17][legacy-17] + [legacy issue 18][legacy-18]

### D-B-011 — 工具函数语言守卫

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-06-28
- **Source**: [legacy issue 22][legacy-22]
- **Choice**: 返回用户可见字符串的工具函数必须有语言守卫。
  典型模式：`return zh ? "中文" : "English";`
  或在调用点包裹 `Options.language` 检查。
- **Rejected**: 在工具函数中直接返回中文（无守卫），导致 EN 模式下显示中文。
- **Rationale**: `_beam_type_name` 等 Layer 3 函数的返回值直接进入 `mprf`/
  消息系统。如果函数内无语言守卫检查，EN 模式下会显示中文。
  这与 Type II 数据（动态格式串）的语言守卫原则一致。
  `scan_untranslated.sh --layer3` 可自动检测 `zh ? "X" : "X"` stub 模式。
- **Scope**: 所有返回用户可见字符串的 `_zh_*` 工具函数、Layer 3 显示函数、
  `zh_names` map 查找函数、`dungeon_feature_name_zh` 等。
- **Tracking issue**: [legacy issue 22][legacy-22]

[legacy-2-godname]: https://github.com/yutio8888/crawl-chn-issues-archive/blob/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/2/TODO_GODNAME.md
[legacy-7]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/7
[legacy-8]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/8
[legacy-9]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/9
[legacy-10]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/10
[legacy-12]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/12
[legacy-13]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/13
[legacy-16]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/16
[legacy-17]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/17
[legacy-18]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/18
[legacy-19]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/19
[legacy-22]: https://github.com/yutio8888/crawl-chn-issues-archive/tree/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/22
[legacy-49-terms]: https://github.com/yutio8888/crawl-chn-issues-archive/blob/d31fccd3eb2c2cd612739646769ee1b45b6dfb01/49/monster-name-terminology.md

---

## Type-D: Context-Sensitive Resolution

These terms have multiple valid Chinese translations depending on context.
The glossary and context_resolve.sh use these tables for disambiguation.

---

### D-D-001 — cast 翻译消歧

- **Type**: D — Context-sensitive resolution
- **Status**: active
- **Date**: 2026-06-30
- **EN term**: cast

| Context | ZH |
|---------|----|
| Generic spellcasting | 施法 |
| Ritualistic/religious | 吟诵 |
| Sacred/divine | 咏唱 |

---

### D-D-002 — blood 翻译消歧

- **Type**: D — Context-sensitive resolution
- **Status**: active
- **Date**: 2026-06-30
- **EN term**: blood

| Context | ZH |
|---------|----|
| Normal usage | 血 |
| Emphatic/literary (god descriptions) | 鲜血 |

---

### D-D-003 — penance 翻译消歧

- **Type**: D — Context-sensitive resolution
- **Status**: active
- **Date**: 2026-06-30
- **EN term**: penance

| Context | ZH |
|---------|----|
| Law gods (Zin, The Shining One) | 惩戒 |
| Self-sacrifice gods (Elyvilon) | 苦修 |

---

### D-D-004 — god 翻译消歧

- **Type**: D — Context-sensitive resolution
- **Status**: active
- **Date**: 2026-06-30
- **EN term**: god

| Context | ZH |
|---------|----|
| Formal, narrative | 神祇 |
| Casual, spoken dialogue | 神 |

---

### D-D-005 — Blood 状态标签翻译消歧

- **Type**: D — Context-sensitive resolution
- **Status**: active
- **Date**: 2026-07-27
- **EN term**: Blood

| Context | ZH |
|---------|----|
| Normal usage | 血 |
| Emphatic/literary usage | 鲜血 |
| `status\|Blood` | 血甲 |

- **Rejected**: `status|Blood → 嗜血`（错误暗示攻击性或血欲）
- **Rationale**: 该状态由流出的血液贴附身体并提供防护；短标签“血甲”与
  长状态“血甲护体”及防御机制一致。此裁定不改变普通或文学语境中的
  `blood → 血／鲜血`。

---

### D-A-039 — Felid → 猫 (玩家种族名)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: 种族名称翻译分析 — Felid 是四足猫，非人形
- **Choice**: 猫（去掉"人"后缀）
- **Rejected**: 猫人（错误暗示人形），猫妖（不必要的修饰）
- **Rationale**: Felid 在游戏中是被描述为智力猫科动物的四足生物，不是猫形类人种族。"猫"简洁准确，符合游戏内设定。Cat → 猫（genus），Feline → 猫科（adj）。
- **Affected files**:
  - `species.cc` ✅ (zh_names map)
  - `dat/i18n/zh/source.txt` ✅ (Felid, Cat, Feline 条目)
- **Tracking issue**: (none — direct fix)
- **Resolved**: 2026-07-09

---

### D-A-040 — Octopode → 章鱼 (玩家种族名)

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-09
- **Source**: 种族名称翻译分析 — Octopode 是触手软体生物，非人形
- **Choice**: 章鱼（去掉"人"后缀）
- **Rejected**: 章鱼人（错误暗示人形），章鱼怪（不必要的贬义）
- **Rationale**: Octopode 在游戏中是不可穿戴靴子/手套/斗篷的触手状软体生物，不是章鱼形类人种族。"章鱼"简洁准确。Octopus → 章鱼（genus），Octopoid → 章鱼形（adj）。
- **Affected files**:
  - `species.cc` ✅ (zh_names map)
  - `dat/i18n/zh/source.txt` ✅ (Octopode, Octopus, Octopoid 条目)
- **Tracking issue**: (none — direct fix)
- **Resolved**: 2026-07-09

---

### D-B-013 — 物品命名结构模式（所有类别）

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: Item naming design review (docs/design-item-naming.md)
- **Choice**: 全物品类别中文命名结构规则如下：

| 类别 | EN 模式 | ZH 模式 | 示例 |
|------|---------|---------|------|
| 武器品牌(adj类) | `brand_adj + body` | `adj + body` | 烈焰之剑、疾速匕首 |
| 武器品牌(非adj) | `body of brand` | `brand之body` | 防护之剑、电击之杖 |
| 护甲附魔 | `body of ego` | `ego之body` | 火焰抗性之袍、潜行之斗篷 |
| 弹药品牌(postfix) | `body of brand` | `brand之body` | 剧毒之飞镖 |
| 药水 | `potion of effect` | `effect药水` | 治疗药水、加速药水 |
| 魔杖 | `wand of effect` | `effect魔杖` | 火焰魔杖、麻痹魔杖 |
| 法杖 | `staff of type` | `type法杖` | 火焰法杖、咒法法杖 |
| 卷轴 | `scroll of effect` | `effect卷轴` | 鉴定卷轴、传送卷轴 |
| 书籍 | `book of type` | `type之书` | 火焰之书、召唤之书 |
| 手册 | `manual of skill` | `skill手册` | 长剑手册、火焰魔法手册 |
| 珠宝 | `ring/amulet of effect` | `effect戒指/项链` | 防护戒指、再生项链 |
| 神器 | `basename of name` | `name之basename` | 赛瑞博之剑、特洛格之怒 |
| 随机神器 | `basename of X` | `Xbasename` | 闪电之剑、毁灭之棍 |

- **Rejected**: 珠宝目前暂不加"之"（原因：部分效果名已含"之"→"守护之灵之戒指"需额外处理；待后续统一）
- **Rationale**: 统一的结构模式便于玩家理解和记忆，也为新条目翻译提供明确指引
- **Scope**: 所有 `item-name.cc` 和 `artefact.cc` 中的 ZH 命名逻辑
- **Tracking issue**: docs/design-item-naming.md

---

### D-B-014 — 物品基础名翻译风格

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: Item naming design review
- **Choice**: 物品基础名遵循以下翻译风格：
  1. **材料/类型 + 甲/盾/匕/剑/斧/锤/杖**：皮甲、板甲、小圆盾、长剑、战斧、钉头锤、法杖
  2. **种族/神性 + 之 + 武器类型**：恶魔之刃、善灵之刃、神圣之鞭
  3. **龙鳞甲**：X龙鳞甲（火龙鳞甲、冰龙鳞甲、金龙鳞甲）
  4. **Pair of** / **复数**：中文跳过，直接用单数基础名
  5. **品牌/附魔名**：统一二字或四字格式（烈焰、寒霜、神圣惩戒、火焰抗性）
- **Rejected**: 
  - 英文直译会将 `pair of boots` 译为“靴子的一对”（不符合中文习惯）
  - 混合使用"的"和"之"（统一用"之"）
- **Rationale**: 中文命名应简洁自然，符合游戏内物品显示区域的长度限制。二字品牌名利于在有限空间显示。龙鳞甲统一命名帮助玩家快速识别护甲类型
- **Scope**: `item-name.cc` 中所有 `T_()` 基础名字典条目

---

### D-B-015 — Demon/Sacred/Eudemon 前缀统一

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: Item naming design review
- **Choice**: 
  - `demon` 在物品名中 → `恶魔`（demon blade→恶魔之刃, demon whip→恶魔之鞭, demon trident→恶魔三叉戟）
  - `eudemon` → `善灵`（eudemon blade→善灵之刃）
  - `sacred` → `神圣`（sacred scourge→神圣之鞭）
- **Rejected**: `demon→魔`（太短，且与怪物名"恶魔"不一致）
- **Rationale**: 保持与怪物分类命名一致（demon→恶魔已在 D-A-034 中确定）。prefix+之+base 格式适用于"附魔武器"命名模式
- **Scope**: `source.txt` 中的武器基础名条目，以及所有引用这些前缀的描述文件

---

### D-B-016 — 武器品牌翻译词典（全表）

- **Type**: B — Rule ruling
- **Status**: active
- **Date**: 2026-07-12
- **Source**: Item naming design review (consolidation of zh_weapon_brands_*)
- **Choice**: 以下为武器品牌的完整中文翻译对照表（verbose/terse/adj 三形式）：

| EN (verbose) | EN (terse) | EN (adj) | ZH (names) | ZH (adj) | 注 |
|-------------|-----------|---------|------------|---------|----|
| flaming | flame | flaming | 烈焰 | 烈焰 | — |
| freezing | freeze | freezing | 寒霜 | 寒霜 | — |
| holy wrath | holy | holy | 神圣惩戒 | 圣光 | — |
| electrocution | elec | electric | 电击 | 雷电 | — |
| venom | venom | venomous | 剧毒 | 剧毒 | — |
| protection | protect | protective | 防护 | 防护 | adj=name |
| draining | drain | draining | 汲取 | 汲取 | 与 vampirism 区分 |
| speed | fast | fast | 疾速 | 疾速 | — |
| heavy | heavy | heavy | 沉重 | 沉重 | adj=name |
| vampirism | vamp | vampiric | 吸血 | 吸血 | — |
| pain | pain | painful | 痛苦 | 痛苦 | — |
| antimagic | antimagic | antimagic | 禁魔 | 禁魔 | adj=name |
| distortion | distort | distorting | 扭曲 | 扭曲 | — |
| chaos | chaos | chaotic | 混沌 | 混沌 | — |
| penetration | penet | penetrating | 穿透 | 穿透 | — |
| reaping | reap | reaping | 收割 | 收割 | — |
| spectralising | spect | spectral | 幽魂 | 幽魂 | — |
| rebuke | rebuke | rebuking | 斥责 | 斥责 | — |
| valour | valour | valourous | 勇武 | 勇武 | — |
| entangling | entangle | entangling | 缠绕 | 缠绕 | — |
| sundering | sunder | sundering | 碎裂 | 碎裂 | — |
| concussion | concuss | concussing | 震荡 | 震荡 | — |
| devious | devious | devious | 狡诈 | 狡诈 | adj=name |
| acid | acid | acidic | 酸蚀 | 酸蚀 | — |
| confusion | confuse | confusing | 混乱 | 混乱 | v34+ internal |
| weakness | weak | weakening | 弱化 | 弱化 | v34+ |
| vulnerability | vuln | will-reducing | 意志削弱 | 意志削弱 | v34+ |
| foul flame | foul flame | foul flame | 秽焰 | 秽焰 | v34+ |

- **Rejected**: 英文 terse 形式直接音译（"flame→弗莱姆"），保持全部意译
- **Rationale**: 统一 adj 和 name 形式，除部分特殊项外尽量一致。
  `draining` 表示汲取并削弱目标，三形统一为“汲取”；
  `vampirism` 会把造成的伤害转化为生命值，三形统一为“吸血”。
  两者不得再共用“吸血”。
- **Scope**: `source.txt` 中的 `weapon_brands_verbose[]` / `weapon_brands_terse[]` / `weapon_brands_adj[]` 对应 T_() 条目
- **Note**: 品牌名翻译统一由 `source.txt` 管理；无同形冲突的形式使用
  `T_()`，`draining/drain` 等与其他消费者同键但译义不同的形式使用
  `C_()` 上下文条目。不得依赖重复键覆盖。

### D-B-017 — 基础武器名称纠偏（结构、材质与系列关系）

- **Type**: B — Naming revision
- **Status**: active
- **Date**: 2026-07-13
- **Source**: 基础武器名称复审；对照 `item-prop.cc` 的武器类别、物品描述和法术命名规则中的“忠实且不误导”“系列一致”原则
- **Choice**:
  - `arbalest`：钢弩 → **重弩**。原译把描述中的钢制结构误当成名称限定；`arbalest` 的核心区别是重型弩，不应凭描述添加材质。
  - `dire flail`：恐怖链枷 → **双头链枷**。`dire` 在此是武器型号/规模语义；“恐怖”表达情绪而未区分武器结构，改用稳定的双头结构信息。
  - `morningstar` / `eveningstar`：流星锤 / 黄昏之星 → **晨星锤 / 暮星锤**。两者是对应的钉头锤武器名称，统一保留 morning/evening 的系列差异，并明确武器类别。
  - `executioner's axe`：刽子手之斧 → **刽子手斧**。基础武器名采用紧凑的“修饰语+武器类别”结构；“之”仅用于品牌或 `of` 属格结构。
  - `great mace`：大战锤 → **巨型钉头锤**。`mace` 应与基础名 `mace` 的“钉头锤”词根一致，不能改译为 hammer（战锤）。
  - `quarterstaff`：铁头棍 → **长棍**。物品描述明确为木制战斗棍，原译凭空添加“铁头”；“长棍”保留 quarterstaff 的长棍形制。
- **Rejected**: 保留“钢弩”“铁头棍”等描述性误加材质；将 `eveningstar` 继续译为“黄昏之星”（缺少锤类信息且破坏与 `morningstar` 的对应关系）。
- **Scope**: `crawl-ref/source/dat/i18n/zh/source.txt` 基础武器名条目；不改变品牌、神器专名或物品描述正文。

### D-B-019 — Barding → 马铠（排除"马甲"歧义）

- **Type**: B — Entity ruling
- **Status**: active
- **Date**: 2026-07-14
- **Source**: 玩家反馈——"马甲"有互联网"小号/分身"歧义
- **Choice**: `Barding` → `马铠`
- **Rejected**: `马甲`（游戏玩家首先联想到 sock puppet/小号，而非马用护甲）
- **Rationale**: "马铠"是汉语中马用护甲的正统历史名称（古代亦称"具装"），无网络歧义。`Black Knight's barding` 和描述正文已使用"马铠"，本次统一物品类型名和提示语，消除内部不一致。`centaur barding` 保持"半人马战甲"（centaur 非马，用"战甲"合理）。
- **Affected files**:
  - `dat/i18n/zh/source.txt` ✅（Barding + 提示语两处）
- **Tracking issue**: (none — direct fix)
- **Resolved**: 2026-07-14

---

### D-B-018 — 其他物品名称纠偏与术语登记

- **Type**: B — Naming revision
- **Status**: active
- **Date**: 2026-07-13
- **Source**: 物品基础名、护甲 ego、护符名称复审；对照当前物品描述和实现，遵循“忠实且不误导”原则
- **Choice**:
  - `partisan`：阔刃戟 → **阔头枪**。它是枪头两侧带突出部的长柄枪，不应与 `halberd` 的“戟”混同。
  - `broad axe`：阔斧 → **阔刃斧**。补出 broad 的刃部信息，避免过度省略。
  - `dragon-coil talisman`：龙卷护符 → **盘龙护符**。`coil` 是盘绕形态，不是 tornado/龙卷。
  - `falchion`：弯刃刀 → **弯刃剑**；`old falchion` 同步改为“旧弯刃剑”。物品描述明确为单刃剑，需保留武器类别。
  - `sanguine talisman`：血族护符 → **血色护符**。`sanguine` 指血色/血液意象，不能把效果中的 vampire 反向写入名称。
  - `shadows`（护甲 ego）：暗影庇护 → **暗影**。该 ego 的效果是降低可见距离，不是防护效果。
  - `triple crossbow`：三连弩 → **三弦弩**。当前描述明确为三根弦串联以提高威力，不是三发连射。
- **Rejected**: “阔刃戟”“龙卷护符”“血族护符”“暗影庇护”“三连弩”等会混淆武器类别、形态或机制的译法。
- **Scope**: `source.txt`、旧版本 `old falchion` 条目、神器/测试名称、引文标题和术语表；不改动普通叙事文本中“空气”等自然用语。

---

### D-B-020 — 常规物品与 ego 名称复审

- **Type**: B — Batch naming revision
- **Status**: active
- **Date**: 2026-07-26
- **Source**: 390 项常规物品、武器品牌、护甲 ego 与首饰效果冻结清单复审；
  对照当前英文描述、枚举身份、显示名生产路径和实际机制
- **Choice**:
  - `quill talisman → 棘刺护符`，因为这里的 `quill` 由仙人掌状外观、
    遍体尖刺和近战反伤共同限定为棘刺，而非羽毛。
  - `potion of moonshine → 私酒药水`，避免把蒸馏烈酒误解为月光。
  - `scroll of immolation → 内焰卷轴`，与其施加的 `Inner Flame`
    机制一致，且不再误示读者自焚。
  - `flux bauble → 变形球`，与 `status|Flux → 变形` 及其扭曲形体的
    效果一致。
  - 物品域 `air → 空气`；护甲 ego `mayhem → 暴乱`、
    `rampaging → 冲锋`、`invisibility → 隐形`、`infusion → 灌注`。
  - 首饰效果 `magic regeneration → 法力再生`、
    `magical power → 法力强化`、`flight → 飞行`。
  - 书名域 `Necromancy → 死灵术`；药水域
    `invisibility → 隐形`；`might → 强效` 后由 D-B-022 修订为“力量”。
- **Context isolation**: 名称域使用 `C_()` 上下文键隔离同形异义。
  保留法术标题 `Invisibility → 隐身术`、`Might → 强壮`、
  `Infusion → 灌注术`、`Flight → 飞行术`，并保留法杖名中的
  `necromancy → 死灵`。武器品牌 `draining` 三形通过上下文键统一为
  “汲取”，不覆盖其他 `drain/draining` 消费者。
- **Weapon brands**: 本批确认 `draining → 汲取`、
  `vampirism → 吸血`、`confusion → 混乱`、`chaos → 混沌`、
  `spectralising → 幽魂` 的三形一致性；完整表以 D-B-016 为准。
- **Description corrections**: 同批修复物品和 ego 描述中的机制条件、
  数值范围、因果关系、技能名、神祇专名及失真的物件结构描述；
  不修改 44 项仅供旧版本兼容的暂缓术语。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/items.txt`
  - `crawl-ref/source/dat/descript/zh/egos.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
- **Supersedes**: D-B-016 中 `draining`、`vampirism` 和 `confusion`
  三行的旧译；D-B-016 表格已同步为本裁决。

---

### D-B-021 — 扩展物品、固定神器与 gizmo 组件复审

- **Type**: B — Batch naming and description revision
- **Status**: active
- **Date**: 2026-07-27
- **Source**: [GitHub Issue #29](https://github.com/yutio8888/crawl-chn-ai-test/issues/29)；
  基线 `01dc9911ec9948aff661f6ec0b9b0a798fcf909d` 的固定神器、未鉴定外观、
  特殊物品身份、gizmo 有限组件及普通物品描述冻结清单
- **Inventory boundary**:
  - `art-data.txt` 的 121 项现行与 19 项已删除兼容固定神器逐项审阅；2 个
    dummy 只作内部生命周期分类。
  - gizmo 最终随机名称不可有限枚举；审阅三个稳定语法槽及其 539 个物理序号
    组件，并保留 `@gizmo_modifier@` 递归 token。
  - 7 项 `unident.txt` 通用描述、19 种佐特符文、尸体语法、金币和佐特宝珠均
    作为稳定玩家身份审阅。随机神器和普通未鉴定最终外观只审有限组件与生成语法，
    不硬编码历史组合总数。
  - 普通物品描述以当前生产 identity 与英文 DB key 为准；D-B-020 仅作校准，
    因没有逐项持久证据卡且 glossary 已变，不整批复用。
- **Naming choices**:
  - `glaive of Prune → 梅干长柄刀`，并统一其 `Prune` 铭文及诅咒消息。
    `Prune` 在当前长描述中确指将持有者变成巨大梅干的双关，不作人名音译。
  - `sword of Cerebov → 塞雷波夫之剑`，跟随 unique 专名
    `Cerebov → 塞雷波夫`。
  - `amulet of the Air → 空气项链`，跟随 D-B-020 的物品域 `air → 空气`；
    `morningstar "Eos" → 晨星锤"厄俄斯"`，跟随 D-B-017。
  - 固定神器传说专名统一为 `Eiolaiphi → 埃奥莱菲`、
    `Rutra → 鲁特拉`、`St. Lee → 圣李`；前两项纠正 Zephyr 与暗夜之袍
    旧译中遗漏或错误的人名，圣李沿用既有译名并明确“圣李修士会”的所属关系。
- **Description choices**:
  - `Shapeshifting → 变形术`、`Hexes → 诅咒系`；
    `Evocations` 当时采用“激活技能”，后由 D-A-052 统一为“魔力释放”；
    删除与当前英文块不符的 Zephyr、盗贼斗篷与术士之镜旧文本，并恢复其余
    固定神器描述中遗漏或误写的条件、因果、专名和玩法后果。
  - `unident` 描述不得凭空加入“古老”“木制”等属性，也不得删去
    `single dose` 或把 `unusually magical` 弱化成“可能有魔力”。
  - 仅中文存在且无普通 producer/兼容 consumer 的 `ring of fire` 与
    `ring of ice` 描述删除；`athame` 与 `athame "Fimbulwinter"` 的固定神器
    兼容依赖保留并单独分类。
- **Gizmo rule**: 普通技术词译成中文；引用专名、工程笑话和伪希腊词根可保留
  或音译。递归 token、物理序号和三个英文 TextDB key 不变。中文组件不反向
  充当存档或协议 identity。
- **Implementation deferrals**:
  - 固定神器长描述当前以本地化显示名查询英文 DB key。
  - gizmo 当前把 locale 生成的最终名称持久化，切换语言后不会延迟本地化。
  两项均由后续 `crawl-coder` 处理，本批不改变 C++、存档 schema 或生成概率。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/unrand.txt`
  - `crawl-ref/source/dat/descript/zh/items.txt`
  - `crawl-ref/source/dat/descript/zh/unident.txt`
  - `crawl-ref/source/dat/database/zh/gizmo.txt`
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-B-022 — Potion of Might → 力量药水

- **Type**: B — Context-specific item naming correction
- **Status**: active
- **Date**: 2026-08-01
- **Source**: release 回归测试；对照 `POT_MIGHT` 的显示名生产路径、物品说明与
  `DUR_MIGHT` 实现
- **Choice**: 药水名称上下文 `potion full name|might → 力量`，最终显示为
  **“力量药水”**。它比“强效药水”更直接表达 `might` 的身体力量含义，也符合
  中文角色扮演游戏的常见命名。
- **Rejected**: “强效药水”没有说明增强对象；“勇力药水”较生僻；“蛮力药水”
  带入原文没有的贬义；“近战强化药水”虽准确却是机制说明，不像自然物品名。
- **Context isolation**: 仅修订药水名称上下文。状态 `Might → 强效` 和法术标题
  `Might → 强壮` 保持不变；物品说明明确其效果只提升近战攻击威力，避免与
  `strength → 力量` 属性混淆。
- **Supersedes**: D-B-020 中 `potion full name|might → 强效` 的单项选择。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/items.txt`
  - `crawl-ref/source/dat/descript/zh/backgrounds.txt`
  - `crawl-ref/source/catch2-tests/test_zh_translation.cc`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-041 — 非 unique 怪物显示名消歧与文学引文例外

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-21
- **Source**: [GitHub Issue #3](https://github.com/yutio8888/crawl-chn-ai-test/issues/3)
  and the archived `monster-name-ssot-nonunique` experiment
- **Problem**: distinct English monsters shared the same Chinese display name,
  while prose databases sometimes used an accidental synonym and sometimes a
  contextually required literary, religious, historical, or lexical rendering.
- **Display-name choices**:
  - `orc sorcerer → 兽人术士`; retain `orc wizard → 兽人巫师`.
  - `alligator snapping turtle → 巨鳄龟`; retain `snapping turtle → 鳄龟`.
  - `Spatial Maelstrom → 空间乱流`; retain `spatial vortex → 空间漩涡`.
  - `zombie → 丧尸`; retain `Jiangshi → 僵尸` for the Chinese
    hopping-vampire entity. Established work titles retain their published
    form, such as 《僵尸世界大战》.
- **Description rule**: when an English monster description explicitly names
  its subject, the Chinese description uses the `source.txt` display name.
  This is a lexical consistency invariant, not permission to replace natural
  Chinese words that refer to a different sense.
- **Quote rule**: ordinary self-reference uses the display-name SSOT
  (`boggart → 博加特`). A quote may retain a different rendering only
  through an exact-key exception with a non-empty contextual reason. Examples
  include Biblical `cherub → 基路伯`, Tolkien's `goblin → 哥布林`,
  natural-history `jackal → 胡狼`, the proper mythic name
  `kraken → 克拉肯`, and lexical `wight → 人`. The blocking checker
  owns the complete executable exception set and rejects stale exceptions.
- **Rejected**: preserving ambiguous display-name collisions; mechanically
  replacing every prose occurrence; global Chinese-word exceptions; treating
  an allowlist as proof that an unrelated future mismatch is valid.
- **Rationale**: map/log identity needs distinct stable names, but literary
  fidelity requires preserving source-specific proper names, established
  scripture terminology, work titles, and genuine alternate senses.
- **Affected authorities**:
  - `dat/i18n/zh/source.txt` and matching ZH prose assets
  - `docs/glossary.md`
  - `.claude/scripts/monster_name_ssot.py`
- **Resolved**: 2026-07-21

---

### D-A-042 — Dispersal → 空间驱离

- **Type**: A — Entity ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 当前法术描述与 `cast_dispersal` 实现复核
- **Choice**: 空间驱离
- **Rejected**: 驱散（Dispersal 旧译；仅否定该法术名，不否定 Dispel 及普通动词“驱散”）
- **Rationale**: `Dispersal` 会将施法者附近的生物传送到远处；成功抵抗的生物仍会被强制闪送一小段距离。“空间驱离”同时表达空间位移和使目标远离，并与已确认的 `Dispel → 驱散` 明确区分，避免误解为解除魔法效果。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt` ✅
  - `crawl-ref/source/dat/descript/zh/spells.txt` ✅
  - `docs/glossary.md` ✅
  - `docs/glossary.utf8` ✅
- **Description correction**: 复核时同步修正“传送掉”“被……被闪送”及
  “被空间的扭曲所混乱”等病句，并明确混乱使用一次独立的意志检定。
- **Resolved**: 2026-07-25

---

### D-A-043 — Mesmerise → 迷魂

- **Type**: A — Entity and terminology ruling
- **Status**: active
- **Date**: 2026-07-25
- **Source**: 当前法术数据、描述、`_mesmerise_los` 与移动限制实现复核
- **Choice**: 迷魂
- **Rejected**:
  - 催眠（旧译；错误暗示睡眠，而法术不施加睡眠）
  - 魅惑（容易与 charming 及阵营控制混淆）
- **Rationale**: 当前 `Mesmerise` 是 5 级怪物诅咒法术，对视野内敌人进行
  意志检定。失败的冒险者无法主动远离施法者，其他生物则陷入
  `ENCH_DAZED`；离开施法者视野会解除玩家的移动限制。“迷魂”保留
  `entrance/mesmerise` 的心智攫取含义，不暗示睡眠或阵营转化，并与既有
  “迷魂宝珠”一致。
- **Terminology scope**: 同批统一直接表示 `mesmerise/mesmerism` 机制的
  法术名、状态短名、冷却、半径、装备说明和消息；自然句中的“迷住”可按
  中文语法保留。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt` ✅
  - `crawl-ref/source/dat/descript/zh/status.txt` ✅
  - `crawl-ref/source/dat/descript/zh/monstatus.txt` ✅
  - `docs/glossary.md` ✅
  - `docs/glossary.utf8` ✅
  - `docs/decisions.md` ✅
- **Supersedes**: `D-C-012` 中暂缓修改 Mesmerise 的历史注记；不影响该
  裁定的元素召唤规则。
- **Resolved**: 2026-07-25

---

### D-A-044 — Arena → 竞技场

- **Type**: A — Entity and terminology ruling
- **Status**: active
- **Date**: 2026-07-26
- **Source**: Issue #28 当前分支、地下城特征与世界显示文本全量审阅
- **Choice**: 竞技场
- **Rejected**:
  - 比武场（语义偏向武术比试，不能覆盖当前分支及场景的通用战斗场地）
  - 角斗场（无依据地限定为角斗用途）
- **Rationale**: 当前 `Arena` 同时出现在分支显示名、出入口特征和世界场景
  文本中。“竞技场”能稳定覆盖这些玩家可见语境，不改变英文
  `BRANCH_ARENA`、feature、DES、lookup 或持久化身份。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/branches.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/world-review-results.md`
- **Resolved**: 2026-07-26

---

### D-A-045 — Gauntlet → 试炼场

- **Type**: A — Entity and terminology ruling
- **Status**: active
- **Date**: 2026-07-26
- **Source**: Issue #28 当前分支、地下城特征与世界显示文本全量审阅
- **Choice**: 试炼场
- **Rejected**:
  - 挑战场（未充分表达连续关卡式试炼）
  - 铁手套（误取普通名词义，完全不符分支机制）
- **Rationale**: 当前 `Gauntlet` 是由连续选择与战斗组成的传送门分支，
  “试炼场”既保留挑战含义，也适用于分支显示名、出入口特征和相关世界文本；
  英文 `BRANCH_GAUNTLET`、feature、DES、lookup 与持久化身份保持不变。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/branches.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/world-review-results.md`
- **Resolved**: 2026-07-26

---

### D-A-046 — Pandemonium → 万魔殿

- **Type**: A — Entity and world terminology ruling
- **Status**: active
- **Date**: 2026-07-27
- **Choice**:
  - `Pandemonium → 万魔殿`
  - `Pandemonium lord → 万魔殿领主`
- **Rejected**:
  - `You pass into a different region of Pandemonium. → 潘德蒙尼姆`
  - `You %1$svisited Pandemonium %2$d time → 潘德莫尼恩`
  - ` the pandemonium lord → 潘德莫尼姆`
  - `One of the many lords of Pandemonium,  → 潘神之域`
  - `One of the many lords of Pandemonium, %1$s has a %2$s%3$s body, %4$s, and %5$s. → 潘神之域`
  - `One of the many lords of Pandemonium, %1$s has a %2$s%3$s body and %4$s. → 潘神之域`
  - `You've emptied out Pandemonium! Nothing left here but demons. → 魔窟`
  - `A powerful Pandemonium lord resides here. → 魔窟领主`
- **Rationale**: “万魔殿”是当前分支、世界显示和实体名称采用的专名；
  “魔窟”只是泛称，无法稳定绑定该世界身份。英文 branch、feature、DES、
  lookup、Lua 比较值和持久化身份保持不变。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `crawl-ref/source/dat/descript/zh/monsters.txt`
  - `crawl-ref/source/dat/descript/zh/unrand.txt`
  - `crawl-ref/source/dat/descript/zh/spells.txt`
  - `crawl-ref/source/dat/database/zh/montitle.txt`
  - `crawl-ref/source/dat/database/zh/wpnnoise.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

| Context | ZH |
|---|---|
| `You pass into a different region of Pandemonium.` | 万魔殿 |
| `You %1$svisited Pandemonium %2$d time` | 万魔殿 |
| ` the pandemonium lord` | 万魔殿领主 |
| `One of the many lords of Pandemonium, ` | 万魔殿领主 |
| `One of the many lords of Pandemonium, %1$s has a %2$s%3$s body, %4$s, and %5$s.` | 万魔殿领主 |
| `One of the many lords of Pandemonium, %1$s has a %2$s%3$s body and %4$s.` | 万魔殿领主 |
| `You've emptied out Pandemonium! Nothing left here but demons.` | 万魔殿 |
| `A powerful Pandemonium lord resides here.` | 万魔殿领主 |

---

### D-A-047 — Repel Missiles → 排斥飞弹

- **Type**: A — Spell and status terminology ruling
- **Status**: active
- **Date**: 2026-07-27
- **Choice**: 排斥飞弹
- **Rejected**: 弹飞弹、弹开飞弹
- **Rationale**: “排斥飞弹”自然表达环绕施术者的排斥场令来袭飞弹偏转的
  防护效果，并能在法术名、状态短标签和紧凑说明中保持一致。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-048 — Erebora / Ereborans → 埃雷博拉／埃雷博拉人

- **Type**: A — Lore proper-name ruling
- **Status**: active
- **Date**: 2026-07-27
- **Choice**:
  - `Erebora → 埃雷博拉`
  - `Ereborans → 埃雷博拉人`
- **Rejected**: 埃瑞博拉、埃瑞博拉人
- **Rationale**: 世界里程碑与固定神器传说描述的是同一古代地域及其居民；
  统一音译可避免同一传说实体跨资产分裂。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/unrand.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-049 — Zonguldrok → 宗古德洛克

- **Type**: A — Lore proper-name ruling
- **Status**: active
- **Date**: 2026-07-27
- **Choice**: 宗古德洛克
- **Rejected**: 宗古多克、宗古尔德罗克
- **Rationale**: 巫师实验室、墓碑、武器噪声和随机书名均指向同一专名；
  统一为现有骷髅与宝剑显示资产采用的“宗古德洛克”。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `crawl-ref/source/dat/database/zh/wpnnoise.txt`
  - `crawl-ref/source/dat/database/zh/randbook.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-050 — lajatang → 双头杖

- **Type**: A — Item base-name ruling
- **Status**: active
- **Date**: 2026-07-27
- **Choice**: 双头杖
- **Rejected**: 月牙铲
- **Rationale**: lajatang 是两端带刃的杖类武器；“双头杖”与当前固定神器
  `lajatang of Order → 秩序双头杖` 的显示名一致，不误指月牙铲这一不同兵器。
- **Affected files**:
  - `crawl-ref/source/dat/descript/zh/unrand.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-051 — Ignis → 伊格尼斯

- **Type**: A — God name ruling
- **Status**: active
- **Date**: 2026-07-31
- **Source**: 用户裁决：与其他神祇本名保持音译统一
- **Choice**: 伊格尼斯
- **Rejected**: 曳焰；曳焰伊格尼斯
- **Rationale**: Ignis 在游戏中作为神祇专名使用；采用音译可与多数神祇本名保持一致。“曳焰伊格尼斯”混合意译头衔与音译本名，造成显示层级重复。`the Dying Flame` 保留为独立长名“垂死之火”。
- **Affected files**:
  - `.claude/scripts/check_consistency.sh`
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/database/zh/godname.txt`
  - `crawl-ref/source/dat/database/zh/godspeak.txt`
  - `crawl-ref/source/dat/database/zh/monspeak.txt`
  - `crawl-ref/source/dat/descript/zh/ability.txt`
  - `crawl-ref/source/dat/descript/zh/backgrounds.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `crawl-ref/source/dat/descript/zh/gods.txt`
  - `crawl-ref/source/dat/descript/zh/monstatus.txt`
  - `crawl-ref/source/dat/descript/zh/status.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`

---

### D-A-052 — Evocations 技能 → 魔力释放

- **Type**: A — Skill terminology ruling
- **Status**: active
- **Date**: 2026-08-01
- **Source**: release 回归测试；对照技能列表、固定神器词条、能力与物品说明
- **Choice**: `Evocations → 魔力释放`；在句中明指技能时写作“魔力释放技能”。
- **Rationale**: “魔力释放”已是技能列表的玩家可见名称，物品、能力和神器词条
  应与之完全一致。“激活技能”与普通动词“激活”混淆，也不遵循技能名；
  “唤术”和“召唤术”容易误指 `Summonings`。
- **Context boundary**: `evoke/activate/activated` 的普通操作、状态或动作仍可译为
  “激活”、“使用”或“释放”；`Summonings` 技能仍为“召唤系”。
- **Supersedes**: D-B-021 和 D-C-037 中 `Evocations → 激活技能` 的历史选择。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/{ability,items,spells,unrand}.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`

---

### D-C-093 — Issue #28 地牢世界显示文本全量审阅

- **Type**: C — Finite inventory translation review
- **Status**: active
- **Date**: 2026-07-26
- **Inventory**: 最终 789 个唯一身份；inventory SHA-256
  `fae158ab3d86729924978f2124d79c05ea3f598d93d6e925171b911cdeb3d335`。
  范围为 40 个分支、211 个地下城特征、14 个传送门家族及 524 个生产
  `.des` 玩家显示槽。最初发现清单的 781 个身份及
  `05dcadd34933fae5b5f62d892e3dbd29acbe5fdf0bac9647d6303809c911d96b`
  已由最终身份纠错取代，不得作为最终覆盖数。上一 readiness 候选的同一
  788 项成员集合及 inventory SHA-256
  `34d8c6bbf8cdb440253fe49435ac7d719921ccad72aec91e506456d5e14d937c`
  保留为审计历史。完整 composite adoption facts 候选
  `3b49625119479dddeaa9aee96790bf2cc056e834fb781bca21b0daf774cd15d8`
  因错误采用首个分隔符前的非生产 TextDB prefix 语义而被 code review
  拒绝；绑定生产 TextDB prefix 语义的新 digest 才是最终结果。
- **Identity correction**: 旧 516 个 `.des` 槽迁移为 496 个：
  12 个 `initmsg` 拼接片段纠正为完整运行时备选项，另排除 8 个地图生成
  坐标／诊断输出；old-only 20、new-only 0，显示 wrapper 前后集合差为 0。
  Readiness 修复随后机械枚举 12 个 Trove 与 15 个 Wizlab 的有限生产标题，
  将同一 761 项成员集合扩展为 788 项；added 27、removed 0。完整映射、
  分类和逐项终态记录于 `docs/world-review-results.md`。本次笔记快照修复将
  Ashenzari 单分支与双分支的两个真实模板分别纳入清单，新增 1 个生产身份，
  形成最终 789 项集合。
- **Choice**: 玩家可见文本采用英文 exact SourceDB key 并在最终显示 sink
  late translate；分支 shortname/abbrev、feature vaultname、DES
  NAME/TAGS/KFEAT/MARKER、比较值、查找身份、协议与持久化值始终保持英文。
- **Context collisions**: 污水道排水口、陵墓嘶声等共享英文片段不得覆盖全局
  key；使用包含完整语境的最终英文句或模板，由后续实现连接。
- **Implemented sinks**: 162 个静态直接显示调用与 21 个动态模板／参数路径在
  最终显示处 late translate。`lm_tmsg.translate_key()` 的 `ranges`、`verb`
  等独立词项使用 trimmed 英文 key；相邻 `initmsg` 字面量先组成完整英文
  runtime key，再由 `lm_tmsg`／`lm_timed` 翻译，禁止登记带尾空格的物理片段。
- **Finite title coverage**: 每个 `trove_milestone(_G, "literal")` 与
  `wizlab_milestone(_G, "literal")` 的有限标题参数都具有独立 inventory
  identity 和 exact SourceDB 中文；解析覆盖相邻字面量、Lua 转义及唯一性，
  缺键、重复键或未枚举生产者均为审计失败。
- **Dynamic titles and persistence**: Trove 与 Wizlab 的玩家显示模板及 title
  参数分别翻译。`crawl.take_note` 保存创建时语言的纯显示快照：仅当完整模板
  及所有字符串参数都有中文时才保存完整中文，否则整条回退英文，避免中英文
  混杂；切换界面语言不会追溯重译已有笔记。milestone、xlog、比较、查找及
  持久化身份仍保持 canonical English。该例外严格限于
  `crawl.take_note → NOTE_MESSAGE.name`：`l-crawl.cc::crawl_take_note`
  负责创建，`Note::save/load` 仅原样往返，`Note::describe`、笔记界面及
  chardump/morgue 为最终显示消费者；milestone 仅处理
  `NOTE_DUNGEON_LEVEL_CHANGE`，且 xlog、Lua 比较、查找和玩法逻辑均不读取
  `NOTE_MESSAGE.name`。此项原始授权不自动推广到其他 note type 或字段。
- **2026-11-01 injury snapshot audit**: 新增的精确例外仅为
  `ouch() → death_description(DDV_TERSE) → NOTE_HP_CHANGE.name`。既有生成器
  已按界面语言生成紧凑伤势与怪物／武器名称；本次补齐有明确生产来源的射线及
  事件名，未知名称原样保留。`Note::save/load` 只原样往返；`Note::describe`
  将 name 放入生命变化的方括号中，笔记界面与 chardump/morgue 仅显示该结果。
  `_is_noteworthy` 的伤势分支只读数值 HP、最大 HP 与回合，`check_milestone`
  只处理 `NOTE_DUNGEON_LEVEL_CHANGE`；直接读取 `note.name` 的插图转储分支
  只处理 `NOTE_USER_NOTE`。未发现此伤势 name 被 xlog、Lua、查找或玩法比较
  使用。原始 score 字段及辅助死因仍为英文，日志仍走英文边界；保存后的伤势
  快照不因界面切换而回译。共享 i18n-safety 与架构文档同步登记此有限例外，
  不改变其他笔记字段的身份约束。
- **2026-11-01 death snapshot and log audit**: 实现域复核补充确认
  `ouch() → death_description(DDV_NORMAL) → NOTE_DEATH.name`，以及 WIZARD
  模拟死亡的 `DDV_VERBOSE` 路径，也原已保存当前语言的显示快照。此次精确纳入
  同样的原样存取／不追溯重译例外；独立的巫师复活英文常量不改。
  `_is_noteworthy` 对死亡笔记无条件接受，`Note::describe` 原样显示 name；
  其余消费者同上，未用此 name 生成协议。复核另发现扩展 xlog 的 tmsg/vmsg
  及死亡 milestone 直接调用 long/short kill message，原无英文 guard；现于
  两个生产 helper 内局部强制英文并恢复界面语言，以 EN/ZH/EN 实际生产回归
  验证，不以读回原始字段代替日志生成验证。此例外仅增加 NOTE_DEATH，
  不扩大到其他笔记类型。
- **Readiness translation corrections**: 污水道实体使用语境键
  `sewer drain → 排水口`，不覆盖全局 `drain → 吸血`；传送门名称统一为
  骨堂、堡垒、冰窟、盐之荒原、试炼场、死灵城；Geryon、Cerebov、
  Mnoleg、Gloorx Vloq 采用词汇表拼写；Pandemonium lord 统一为
  “万魔殿领主”，transporter 统一为“传送器”。
- **Evidence binding**: scanner 从生产 inventory 生成并校验证据卡的
  producer/consumer、触发与持久化边界、mechanics、tokens、事实来源及
  adopted translation；伪造或过期的事实、译文、token 或 evidence
  reference 均使 `coverage_equal` 为 false。
- **Lifecycle boundary**: 已移除、兼容、内部与 dummy 身份保留证据卡，但不
  虚构现役显示译文；仅在恢复生产行为或获得新的玩家显示 sink 后重新进入。
- **Affected files**:
  - `crawl-ref/source/dat/i18n/zh/source.txt`
  - `crawl-ref/source/dat/descript/zh/branches.txt`
  - `crawl-ref/source/dat/descript/zh/features.txt`
  - `docs/glossary.md`
  - `docs/glossary.utf8`
  - `docs/decisions.md`
  - `docs/world-review-results.md`
- **Resolved**: 2026-07-26

---

### D-C-094 — montitle 全量校对（#24 怪物实体域扩展，Issue #71）

- **Type**: C — Finite inventory translation review
- **Status**: active
- **Date**: 2026-08-18
- **Baseline**: `00764b7e06`；glossary SHA-256
  `95eeacf9704e046c2010ef34859b750d2f8a1937ad87c4a86e8a404c98689407`；EN
  `montitle.txt` SHA-256 `06b457700690fcd61d6f82e84da7dfcc61e903b9303394755ec0f48c3656fd2f`。
- **Inventory**: `crawl-ref/source/dat/database/{,zh/}montitle.txt`，86 个
  `<unique-monster dbname> title` 身份，EN/ZH 键 86/86 无不对称。Provenance
  复用 #24（D-C-092）unique-monster identity 集合核对 81/86 专名音译；
  Cassandra、Nobody、Sprozz、Wiglaf、Xak'krixis 5 项为 #24 之后新增的
  unique monster，跨 `descript/zh/monsters.txt`、`graffiti.txt`、
  `monspeak.txt`、`i18n/zh/source.txt` 核对音译一致性，全部通过。
- **Choice**: 86 项中 80 项 `keep`；6 项 `adjust`：
  - `Arachne title`：`编织者阿拉克涅` → `被放逐的阿拉克涅`（英文标题为
    `the Outcast`，原译替换为她的编织者背景，与显示标题语义不符；编织者
    身份保留在 `descript/monsters.txt` 长描述中，标题层面还原“遭放逐”）。
  - `Dowan title`：`多万，多维莎的哥哥` → `多万，杜维莎的哥哥`（`Duvessa`
    专名音译与 #24/自身条目 `Duvessa title` 不一致，修正为统一音译）。
  - `Gastronok title`：`沉思的加斯特罗诺克` → `沉重的加斯特罗诺克`
    （英文 `the Ponderous` 描述其巨型蛞蝓的笨重体型，`descript/monsters.txt`
    称其“出奇聪明”而非以沉思/冥想为特征；2023-10-04 由 `沉重的` 误改为
    `沉思的`，本次还原原意）。
  - `Nergalle title`：`缚魂者内尔加勒` → `内尔加勒，亡者的传说守护者`
    （英文 `Lorekeeper of the Fallen` 对应她终身记录半兽人亡者事迹的设定
    `descript/monsters.txt`；原译改用其“缚魂”战斗机制，替换了标题实际
    语义）。
  - `Nessos title`：`精英半人马涅索斯` → `半人马神射手涅索斯`（英文
    `Markscentaur` 指箭术半人马，`descript/monsters.txt` 强调弓术而非
    “精英”；纳迦同构 `Marksnaga → 纳迦神射手` 已有 [D-A-012] 先例，半人马
    侧同步统一）。
  - `Vashnia title`：`上层精英纳迦瓦什妮亚` → `精英纳迦神射手瓦什妮亚`
    （英文 `Elite Marksnaga`，`descript/monsters.txt` 确认她兼具精英与
    神射手队长身份；原译发明“上层”并丢失神射手语义，按 [D-A-012] 纳迦
    职业命名恢复）。
- **Cross-domain note (non-binding; 已由 D-C-118 更正，保留原记录)**: `Zenata title` 中 `Sheza → 西泽` 与
  `branches.txt`/`monsters.txt` 中神灵 Sheza 音译一致，但法术
  `Sheza's Dance → 谢扎之舞`（[D-C-045]）使用不同音译；两域各自内部一致，
  跨域统一超出本 Issue 范围，留待法术命名域复审时处理，不在本次改动。
- **Glossary bookkeeping note**: 本次 glossary monster-titles 表从"首批 15
  项"扩为完整 86 项时，顺带修正了一处与本次 6 项 `adjust` 无关的历史遗留
  不一致：`Agnes title` 的 glossary 快照行长期停留在 `47c2fefb0b`
  （2026-07-13）写入的 `漫游者艾格尼丝`，但 `montitle.txt` 本身早在
  `8c1b321ab1`（2026-07-14，job-name SSOT 统一）就已改为 `流浪者艾格尼丝`
  并延续至今；glossary 快照此前未同步，与运行时文本不符。本次全表重建从
  当前 `montitle.txt` 派生，一并修正为 `流浪者艾格尼丝`，与文件内容一致；
  `montitle.txt` 本身在本次改动前后均为 `流浪者艾格尼丝`，无内容变化。
- **Rejected alternatives**: 保留原创性主题化意译（如 `编织者`/`缚魂者`/
  `精英半人马`）——均因替换而非补充英文标题的核心语义，不采纳。
- **Affected files**:
  - `crawl-ref/source/dat/database/zh/montitle.txt`
  - `docs/glossary.md`
  - `docs/decisions.md`
- **Resolved**: 2026-08-18

---

### D-C-095 — Issue #147 trunk 迁移 B0 术语定稿

- **Type**: C — Upstream naming migration ruling
- **Status**: active
- **Date**: 2026-10-07
- **Source**: Issue #147，迁移设计 §7.4 与 D3（新增内容全部翻译）；
  固定上游 `1eebc1a289`（0.34.1）→ `43d89d912d`；
  术语候选起点 `6bff4dac4f`。本裁决只修改 glossary、导出与本记录，
  不表示中文资产、defaults 正则或 trunk 发布验收已经完成。
- **Enumeration**:
  - 以两端 `git diff` 和各端名称集合差枚举；YAML 文件名本身不视为显示名。
    `dat/species/*.yaml`、`dat/jobs/*.yaml`、`dat/forms/*.yaml`、
    `dat/mons/*.yaml` 核对 `name`、短名、幼体名、形容词与生成器默认名称；
    `util/job-gen.py` 核对职业分组，`util/form-gen.py` 核对派生形态名。
  - `spl-data.h` 分开核对现行定义与 AXED_SPELL：14 个新标题，以及
    同名但新枚举／新机制的 Phase Shift。名称不变不能证明机制未变。
  - `art-data.txt` 枚举 NAME、INSCRIP 与 DBRAND/DESCRIP 特效名；
    `item-prop.cc`、`item-name.cc` 核对新武器、药水、护符与 bauble；
    `feature-data.h`、`branch-data.h`、`dat/des/portals/` 与
    `dat/des/branches/` 核对地形和门户显示文本。
  - `cloud.cc`、`duration-data.h`、`status.cc`、`mutation-data.h`、
    `ability.cc`、`mon-info.cc` 与相应英文 `dat/descript/*.txt`
    交叉核对新云、状态、形态特征、能力和神器传说专名。
  - 补查命名数据库 montitle、monname、randname、rand_arm、rand_wpn、
    randbook、gizmo 与 colourname 的新增有限组件：Goji 称号、Desdemona、
    虚构元素、神器双关／抽象名、书名寒冷主题及作者专名一并登记。
    randbook 的 _the_book_magic_ → _the_subject_ 等是递归查找身份变更，
    不是新术语；Absolute Zero 作为随机书名主题登记“绝对零度”，
    不将书名组件误当成恢复同名法术。
    mon-lurk.cc 是潜伏者机制类的依据，不把 lurker 误列成新物种。
  - 检查未变化的基础术语，保留并复用，避免重复建立；补登记依赖的
    ghost crab、giant spiked club、occultist、Divine Exegesis 等现行基词。
    `undead` 伪变异复用已存在的 `undead → 亡灵`，不再新建同键。
  - 排除纯数值变化、内部 enum/协议／查找键、YAML 文件与 enum 的对齐改名、
    DES NAME/TAGS 等生成身份及非命名正文。deep elf fire/air mage 文件改名
    不是 pyromancer/zephyrmancer 显示名新增，两端 name 相同。
    Descent 属 ALPHA 可见流程，纳入术语覆盖，不声称本区间新增该模式。
- **Choice**: 逐项 EN、ZH、依据和作用域见 `docs/glossary.md` 各域的
  “trunk B0”表。名称定稿供后续翻译使用；本记录不复制另一套术语表。
- **Series rules and rejected choices**:
  - Gale Centaur 保留 centaur → 半人马，采用“疾风半人马”；拒绝
    “风马人”（丢失已有种族基词）和“甲马人”（不同、已移除种族）。
  - Mystic → 秘术师，Stalker → 潜行者，Metamorph → 变形者；
    不把分组改成职业 Shapeshifter 的“变形人”。旧 Stalker 的同名显示
    词根可复用，当前机制依据是新 YAML，不复用旧职业长描述。
  - Vision → 灵视，Jademantle → 玉衣（短名 Jade → 玉晶），
    Hypnogecko → 迷魂壁虎（短名 Gecko → 壁虎），Mistmane → 雾鬃。
    拒绝 Vision → 幻象（误示幻觉）、Jademantle → 翡翠斗篷（误示独立装备）、
    Hypnogecko → 变色龙（生物类别错误）。
    生成长名 `vision-form`、`jade-form`、`gecko-form`、`mistmane-form`
    分别使用“灵视形态、玉衣形态、迷魂壁虎形态、雾鬃形态”；
    短状态名仍按短名表使用，不将长短名混成不同机制。
  - Dragon Veins → 龙脉，四个触发法术使用“龙脉（火／冰／气／土）”；
    地形分别使用“火／冰／气／土龙脉”。脉络是 ley lines，不是龙的血管。
    Ice Thorns → 冰棘，Sirocco → 灼热风；拒绝“冰灾”和“沙尘暴”，
    原名与当前机制均不支持增添规模或沙尘。
  - Stampede → 奔踏，所有法术、状态、变异同根，区别 Rampage → 冲锋。
    Touch、Bolt、Ufetubus、Brambles 的基础构词沿用已有体系。
  - Gulch → 污渠：英文分支描述明确为宝库的排水、废料和诱变实验空间。
    拒绝孤立字面“峡谷”（误导空间）、“下水道”（与既有 Sewer 辨识度低）。
  - telencephalon → 端脑保留原作解剖学命名；不改成原文没有的“脑魔”。
    mongrel wurm → 杂种蠕龙保留杂交龙形生物；不译普通“杂种蠕虫”。
  - 既有物件基词沿用“仪式匕首、巨刺棍、长柄斧、幽灵螃蟹”；
    新神器名按显示名翻译，不用 OBJ 底层 subtype 改写 bone scales 或
    staff of Five Virtues。Stagehand 按舞台工这一角色译，不擅设人名。
- **Random-name lexical evidence**: 这些是随机命名组件，不是新增游戏状态或
  战斗效果，近义组件允许同译。Apeiromancy 的“无穷术”按 apeiro 词根
  推导，不把它当成新学派；旧 Apeoromancy 保留同译兼容。
  来源数据及注释决定类别，词义补充核对 [DSL Cauldrife](https://dsl.ac.uk/entry/snd/cauldrife_adj_adv)、
  [DSL Nither](https://dsl.ac.uk/entry/snd/nither)、
  [DSL Oorie](https://dsl.ac.uk/entry/snd/oorie)、
  [Merriam-Webster Key-cold](https://www.merriam-webster.com/dictionary/key-cold)、
  [Collins Pernio](https://www.collinsdictionary.com/dictionary/english/pernio)、
  [Frazil](https://www.dictionary.com/browse/frazil)、
  [Infrigidation](https://www.etymonline.com/fr/word/infrigidation)、
  [Nixious 历史释义](https://www.phrases.org.uk/meanings/181700.html)。
  不把 Nixious 误读成 noxious，不把 Hibernal 误读成冬眠，
  不把 Subnivean 误读成零下。
- **Renames / compatibility**:
  - Armataur → Gale Centaur 是种族替代，不是同物种的中文润色：
    “甲马人”标记为 trunk 已移除，保留 0.34.1 和 deprecated YAML 兼容。
  - Battlemage → Elementalist 只发生在先祖类型及相关菜单／能力名：
    当前采用“元素使”，旧“战斗法师”保留历史先祖兼容；一般传说中的
    battlemage（如 Yara）不受本裁决改名。
  - **Ogre → Oni 不属于本区间种族改名**：基线 `dat/species/oni.yaml`
    已有 `name: Oni`；两端都是 Oni。Lua 种族比较更新为 Oni 是纠正旧比较值，
    不废止仍存在的 ogre 怪物及“食人魔”；种族 oni → 鬼继续有效。
  - cursed → bound 仅替换 Ashenzari 装备绑定的显示用语：前缀
    “束缚”、括注“（已束缚）”、菜单／费用“已束缚物品”、动作
    “束缚／解除束缚”、仪式“束缚仪式”、意象“枷锁”。
    原 core `curse → 诅咒` 补充适用边界，不全局替换诅咒、死亡诅咒、
    curse skull/toe 或 bound soul。内部 `cursed()`、CURSE 枚举仍是英文。
    后续中文 defaults 规则应配对当前显示形式；B0 不改任何正则。
  - Divine Vigour → Aura of Vigour 的能力菜单使用“活力光环”；
    效果名 divine vigour 仍为“神圣活力”，旧能力标题保留兼容。
    Pacify 和 Divine Alms 是当前独立显示能力，不继承旧治疗能力名。
  - glaive of Prune → partisan of Prune：词根“梅干”及 D-B-021 的双关
    保持有效；当前武器显示“梅干阔头枪”，旧“梅干长柄刀”保留历史兼容。
    amulet of the Four Winds → amulet of Tranquility：当前“宁静项链”，
    旧“四方之风项链”保留历史兼容。
  - Summon Ufetubus → Ufetubi Swarm、Wall of Brambles → Cage of Brambles：
    新机制采用新标题，旧标题标记为 trunk 已替代，仅保留历史兼容。
  - Phase Shift：采用“相位变换”，更新旧 glossary 的“暂缓，恢复时复审”
    为当前已复审。新法术使身体稍偏离常规空间，对无 SInv 攻击者有闪避
    优势并隐藏伤势；不是旧版纯 EV 增益。SPELL_PHASE_SHIFT_OLD 保留旧身份。
  - deflecting missiles 取代 repelling missiles 怪物状态标签，复用
    Deflect Missiles → 偏转飞弹；不重译现存 Repel Missiles 法术。
- **B0 review correction (2026-10-07)**: 维护者确认 Carina 指星座船底座：
  `unrand.txt` 的 "a paean to the heavens far above" 与 `art-data.txt` 的
  ShootingStar 铭文及生成流星的效果共同构成星空语境证据。
  定稿 `Carina → 船底座`、`giant spiked club "Carina at Dusk" → 巨刺棍"暮色船底座"`。
  “暮色船底座”将 dusk 作为时景修饰星座，采用自然、简洁的名词短语。
  旧“卡里纳／卡里纳暮色”因误作未确认专名音译而废止，不再作为候选。
  库利巴木、兹米苏娅／因佐娅、玉衣维持现有定稿。
- **Human-review candidates**: 本次已选定保守方案，不留无译名条目。
  以下若要采用典故／更具体释义，需要维护者后续裁决：
  - coolibah：采用“库利巴木”；候选“库利巴桉”。英文只明确树木材质，
    后者加入植物分类，需要可靠释义，不能由材质句推断。
  - Zmysua、Yntzoia：采用“兹米苏娅、因佐娅”；候选“兹米斯娅、因佐伊娅”。
    无读音说明，短音译易读，较长方案保留更多字母映射，维护者可复核。
  - Jademantle：采用“玉衣”；候选“玉晶披覆”。前者凝练且保留 mantle，
    后者机制更直观但较长；短名 Jade 已明确为“玉晶”。
- **Supersedes / narrows**: D-B-021 仅 glaive of Prune 的现行武器基词及
  athame 的“仅兼容”状态由本次上游内容替代，双关解释不废止；
  既有法术复审中 Phase Shift 的暂缓状态及 Summon Ufetubus、
  Wall of Brambles 的“现行”范围限定为 0.34.1。其他旧裁决保持有效。
- **Affected files**: `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`。

---


### D-C-096 — Issue #147 B0-2 缺失术语登记与 mutagenic 统一

- **Type**: C — Terminology registration and consistency ruling
- **Status**: active
- **Date**: 2026-10-07
- **Source / scope**: B1 hints、desc-a、desc-b 报告；候选起点 `d9c1185a5c`。
  核对当前 `dat/i18n/zh/` catalog，以及 `dat/descript/*.txt` 和
  `dat/descript/zh/*.txt` 按英文查找键配对的正文。只登记术语、导出、记录裁决；
  以下资产位置是交接清单，本提交不修改任何译文资产。
- **Registration**: 缺失的 16 组术语按领域登记于 `docs/glossary.md` 的
  “B0-2”表；近似的 West Wind's embodiment、Throw Barbs 只复用其词根，
  不另造译法，不覆盖既有法术名称。desc-a 反查确认：
  `attacks of opportunity`、`barbs`、`dazed`、`fenstrider witch`、`West Wind`。
  sanguine talisman 原文实际为 `daze`，使用同一状态词根。
- **Context boundaries**:
  - piety 的资源／数值名和标签为“虔诚值”；一般叙述可简称“虔诚”，
    神眷作为神祇好感的解释性释义。数值标签“虔诚度”及明确的数额／
    消耗参数按表修订；不将“虔诚的信徒”机械改成“虔诚值的信徒”。
  - aptitude 的技能训练参数采用“资质”；Dowan 描述中的一般魔法天赋
    不属于种族训练参数，保持原样。encumbrance rating 采用“负重等级”，
    是护甲对动作／施法的阻碍参数，不表示背包重量。
  - travel exclusion 采用“禁区”，保留“旅行禁区／移动禁区”作为解释性
    限定，不保留“排除区域”作为另一套名称；该标记不禁止手动行走。
  - enlightenment 药水与效果采用“启迪”；入祭坛的普通宗教 enlightenment
    可保留“觉悟”。ambrosia 药水词根采用“神食”，作用状态采用“神食酣醉”；
    hive talisman 的 `ambrosial nectar` 是普通传说修辞，不强制替换成药水名。
  - noxious fumes 的命名及明确指称该云类型的正文采用“毒烟”，
    与 poison gas 的“毒气”区分；云描述的性质说明无需硬插名称。
  - ley line 采用“地脉”。Dragon Veins 英文明确为贯穿地牢的元素能量
    脉络；“魔法”是语境修饰，可写“元素能量地脉／土魔法地脉”等。
    拒绝把“魔法地脉”另立为不允许修饰组合的固定长名；Dragon Veins 与
    可踏入的具体地形仍叫“龙脉”，不改已有法术或地形身份。
- **Mutagenic distribution**（基点逐键统计，大小写不敏感；不以中文全文词频
  代替语义配对，不把英文查找键当成漏译）:
  - `dat/i18n/zh/source.txt` 共 18 个含 mutagenic 的英文键：15 条对应
    “变异”（含已定稿的 Mutagenic Gaze 名称 1 条）、2 条对应“突变”、
    1 条对应“致变”，0 条对应“诱变”。其他中文 catalog 文件无此词。
  - 英文 descript 共 14 个相关条目、16 次出现（正文 12 次、查找键 4 次）。
    按配对条目归类：6 条正文直接采用“诱变”（Gulch、净化诱变催化器、
    glowing orange brain、radroach、Yara's Violent Unravelling、Contam）；
    3 条采用“变异”（环绕雾气怪物状态、neqoxec、Mutagenic Gaze 正文）；
    1 条“致变”（potion clouds）；1 条释义“诱发变异”（Warp Body）；
    1 条省略对应能量／倍量表述（contamination susceptible）；
    2 条仅在英文查找键中出现（mutagenic fog cloud、A mutagenic drain）。
    仅键出现的两条保留英文身份；前者中文正文已有“诱变辐射”。
- **Mutagenic choice**: 生产性形容词及普通复合名词统一使用“诱变”词根，
  表达“使生物发生变异”的致因关系；energy、power、glow、radiation、fog、
  serum 和 drain 等组合见 glossary。保留已定稿的固定法术名
  `Mutagenic Gaze → 变异凝视` 作为明确例外；其描述正文使用“诱变能量”。
  不把该名称例外扩展到其他普通复合词。mutation／mutate 指变异本身或
  发生变异，仍使用既有“变异”，如“变异药水”及“造成有害变异”。
  Warp Body 的完整释义“诱发变异的腐化力量”符合致因关系，保留。
- **Rejected alternatives**: 全部采用“变异”会混淆过程／结果与致因，且与
  既有 Contamination 的“诱变辐射”和 B0 排水口词根分裂；“致变”虽能表达
  致因，当前只用于 fog，缺乏机制上的独立分类依据。不以 fog／energy
  作为任意分界。强制重命名已确认的“变异凝视”则会推翻现行法术裁决，
  本次用明确固定名称例外保留。两条 mutagenic power 的“突变能量”改为
  “诱变力量”，同时保持原文 power 与 energy 的语义区别。
- **Song-title choices**: 引文署名采用项目译名，不声称官方／通行中文曲名；
  不改英文查找键或引文归属。
  - A Whiter Shade of Pale 选《更淡的苍白》；保留反常的色彩意象，
    比《更浅一层的苍白》简洁自然，不添加原题没有的层级量词。
  - One of Us Cannot Be Wrong 保留《我们之中有一个不会错》；
    cannot be wrong 的情态不等于“必有一人是对的”的肯定判断，
    不采用后一候选。本条资产无需修改（`quotes.txt:3784`）。
- **Deferred asset changes**: 以下行号固定对应 `d9c1185a5c`，由各文件负责
  译者修订。每行指中文译文，不允许改动英文 key、Lua、格式符或控制标记。
  仅术语省略的两条须对照完整英文补齐相关分句，不以本表片段代替全句。

| 资产位置（相对仓库根，译文行） | 当前用词 | 修订要求 | 术语 |
|----|----|----|----|
| `crawl-ref/source/dat/descript/zh/features.txt:428` | 蜘蛛巢 | 蜘蛛巢穴 | Spider Nest |
| `crawl-ref/source/dat/descript/zh/gods.txt:379` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/descript/zh/monstatus.txt:558` | 变异雾气 | 诱变雾气 | mutagenic |
| `crawl-ref/source/dat/descript/zh/monsters.txt:857` | 倒钩 | 倒刺 | barbs |
| `crawl-ref/source/dat/descript/zh/monsters.txt:1769` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/descript/zh/mutations.txt:941` | 你更容易受到魔法污染的影响，使其更快积累。 | 按英文补齐“从魔法污染中吸收双倍诱变能量”；不得仅替换词语而遗漏倍量条件 | mutagenic（省略） |
| `crawl-ref/source/dat/descript/zh/mutations.txt:1190` | 负重评级 | 负重等级 | encumbrance rating |
| `crawl-ref/source/dat/descript/zh/mutations.txt:1416` | 致变雾气 | 诱变雾气 | mutagenic |
| `crawl-ref/source/dat/descript/zh/quotes.txt:3749` | 《更浅一层的苍白》 | 《更淡的苍白》 | 歌曲题名 |
| `crawl-ref/source/dat/descript/zh/spells.txt:526` | 蜘蛛巢 | 蜘蛛巢穴 | Spider Nest |
| `crawl-ref/source/dat/descript/zh/spells.txt:850` | 有害烟雾 | 毒烟 | noxious fumes |
| `crawl-ref/source/dat/descript/zh/spells.txt:921` | 有毒烟雾 | 毒烟 | noxious fumes |
| `crawl-ref/source/dat/descript/zh/spells.txt:946` | 负担等级 | 负重等级 | encumbrance rating |
| `crawl-ref/source/dat/descript/zh/spells.txt:1831` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/descript/zh/spells.txt:2109` | 元素能量脉络 | 元素能量地脉 | ley line |
| `crawl-ref/source/dat/descript/zh/status.txt:176` | 有刺 | 有倒刺 | barbs |
| `crawl-ref/source/dat/descript/zh/status.txt:177` | 这些刺 | 这些倒刺 | barbs |
| `crawl-ref/source/dat/descript/zh/tutorial.txt:501` | 有毒气体 | 毒烟 | noxious fumes |
| `crawl-ref/source/dat/i18n/zh/source.txt:1790` | 晕眩 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:2510` | 虔诚增长 | 虔诚值增长 | piety（数值） |
| `crawl-ref/source/dat/i18n/zh/source.txt:3783` | 变异光芒 | 诱变光芒 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:4532` | 晕眩 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:4532` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:4535` | 晕头转向 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:4688` | 变异光芒 | 诱变光芒 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:5219` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:5222` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:5225` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:5228` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:5493` | 排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:5763` | 排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:5808` | 排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:6543` | 排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:7183` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:7606` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:7639` | 被标记为排除 | 设有禁区标记 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:9164` | 排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:9506` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:10729` | 探索排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:17798` | 恍惚 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:18971` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:20144` | 晕眩 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:20654` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:21338` | 恍惚 | 眩晕（原建议，已更正：按迷魂处理） | dazed／daze（原误分类，已更正：DUR_MESMERISED） |
| `crawl-ref/source/dat/i18n/zh/source.txt:24060` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:24066` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:24537` | 突变能量 | 诱变力量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:24666` | 突变能量 | 诱变力量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:24834` | 仙酿 | 神食 | ambrosia |
| `crawl-ref/source/dat/i18n/zh/source.txt:26637` | 负重评级 | 负重等级 | encumbrance rating |
| `crawl-ref/source/dat/i18n/zh/source.txt:27598` | 负重评级 | 负重等级 | encumbrance rating |
| `crawl-ref/source/dat/i18n/zh/source.txt:27859` | 旅行排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:29503` | 虔诚消耗 | 虔诚值消耗 | piety（消耗参数） |
| `crawl-ref/source/dat/i18n/zh/source.txt:33112` | 震慑 | 眩晕 | dazed／daze |
| `crawl-ref/source/dat/i18n/zh/source.txt:33422` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:33425` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:33431` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:33434` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:33449` | 虔诚度值 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:34767` | 排除区 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:35277` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:35634` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:35805` | 天赋 | 资质 | aptitude |
| `crawl-ref/source/dat/i18n/zh/source.txt:36027` | 虔诚度 | 虔诚值 | piety |
| `crawl-ref/source/dat/i18n/zh/source.txt:36187` | 致变雾气 | 诱变雾气 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:37771` | 尖刺 | 倒刺 | barbs 状态 |
| `crawl-ref/source/dat/i18n/zh/source.txt:38341` | 仙酒醉 | 神食酣醉 | ambrosia 状态 |
| `crawl-ref/source/dat/i18n/zh/source.txt:38899` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:38902` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:38905` | 变异能量 | 诱变能量 | mutagenic |
| `crawl-ref/source/dat/i18n/zh/source.txt:40417` | 探索排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:40420` | 探索排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:40441` | 探索排除区域 | 禁区 | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:40537` | 能力倾向表 | 资质表 | aptitude |
| `crawl-ref/source/dat/i18n/zh/source.txt:40732` | 相对于当前 | 按英文补齐“以资质为零的技能从零级升到一级所需的经验值为基准” | aptitude（省略） |
| `crawl-ref/source/dat/i18n/zh/source.txt:40834` | 排除区域 | 禁区；同句“排除标记”改为“禁区标记” | travel exclusion |
| `crawl-ref/source/dat/i18n/zh/source.txt:40903` | 被标记为已排除 | 设有禁区标记 | travel exclusion |

- **Supersedes / narrows**: 补充 D-C-095 的 mutagenic 词根边界；
  Mutagenic Gaze 固定法术名及其他既有法术／神器定稿维持有效。
- **Affected files**: `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`。

- **Scope split**（B0-2 审查补充）: 维护者逐行比较上表各唯一位置的中文，
  以其在 `d9c1185a5c` 与稳定版 D（`d1a7d2d36b`）中是否完全相同，
  判定修订所属范围。结果为 3 处 trunk 新增位置、73 处稳定版共享位置，
  共 76 个唯一位置；`source.txt:4532` 的两项修订属于同一位置。
  - 以下 3 处 trunk 新增位置由 B1 译者在本次迁移中修订：
    `crawl-ref/source/dat/descript/zh/mutations.txt:1416`、
    `crawl-ref/source/dat/descript/zh/quotes.txt:3749`、
    `crawl-ref/source/dat/descript/zh/spells.txt:2109`。
  - 其余 73 处共享位置转交稳定线后续任务，不在本次 trunk 迁移中修改。
    按迁移设计 §8 的同步规则，两边都涉及的翻译修复先落在稳定版，
    再前向合并到 trunk。执行时以稳定线 HEAD 为准重新定位；上表行号
    只对应 `d9c1185a5c`，不得直接作为稳定线修订行号。
  - 在共享修复前向合并之前，trunk 上新写的内容一律使用本次定稿的新术语，
    已有共享条目暂时保持旧用词。这是已知的暂时不一致；本段限定上表的
    执行范围与顺序，不撤回已采纳的术语、mutagenic 裁决或歌曲题名。


#### 逐线落实（Line landing）

以下按 trunk D-C-096 的 Deferred asset changes 术语组逐线核销，位置按 stable `3408cc097a` 与
trunk `fc8be76fe3` 重新定位；路径均以 `crawl-ref/source/dat/` 为前缀。
“已落地”引用实际资产提交，不把术语登记或当前状态当成已落实的证明。
共享修复 `cad4bcba74` 经 PR #164（merge `0d110783c5`）进入 stable；
trunk 未自动继承该提交，须分别核对。此表只记落实情况，不改原裁决及例外。

| 原清单术语组 | stable | trunk |
|---|---|---|
| Spider Nest | 已落地：`cad4bcba74`，features 与 Forceful Invitation 正文 | 已落地：features `25bc143246`、spells `8635fc61df`，均为“蜘蛛巢穴” |
| piety（数值、消耗参数、标签） | 已落地：`cad4bcba74`；Notes 星级拼接按 D-C-097 为“虔诚等级” | 已落地（部分旧归因已撤回，见下文“本轮落地、保留与撤回”）：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未完全落地：`i18n/zh/source.txt:2600` 捐赠数额仍为“虔诚增长”、`:31759` 仍为“虔诚消耗”、`:37860` Notes 星级句架仍为“虔诚度”（应按 D-C-097 区分等级）；不把普通“虔诚的信徒”计作残留 |
| mutagenic energy/energies | 已落地：`cad4bcba74`，含 neqoxec 与 Mutagenic Gaze 正文 | 已落地：`cb70b86b73`，PR #301（merge `fc8be76fe3`）；包含 source 与 neqoxec 的残留修复，既有 Gaze 正文保持“诱变能量” |
| mutagenic power | 已落地：`cad4bcba74` | 已落地：`38a8e1e4ec`，PR #301，两条四肢消息为“诱变力量” |
| mutagenic glow | 已落地：`cad4bcba74` | 已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未落地：`i18n/zh/source.txt:3933`、`:4877` 仍为“变异光芒” |
| mutagenic fog（普通正文与云名） | 已落地：共享 monstatus/source 由 `cad4bcba74` 修复；trunk 新增 potion clouds 条目不存在于本线，不适用 | 已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未完全落地：potion clouds 的“诱变雾气”已由 `821c66c9ed` 落地；`descript/zh/monstatus.txt:559` 仍为“变异雾气” |
| contamination susceptible（双倍诱变能量分句） | 已落地：`cad4bcba74`，保留来源与倍量 | 已落地：正文 `d20758170b`；当前 mutations 与 source 均保留来源与倍量 |
| encumbrance rating | 已落地：`cad4bcba74` | 已落地：mutations `df0d11a8b9`、spells `8635fc61df`、source `4486e1fadd`，为“负重等级” |
| barbs 普通正文 | 已落地：PR #306（merge `b1c7970985`，目标 `chn-0.34.1-base`；原候选 `codex/dc096-assets-stable @ 7dd24f4788`）。历史核对：未完全落实：`cad4bcba74` 曾改为“倒刺”；`ed26247a5c` 后当前 crystal echidna 在 `descript/zh/monsters.txt:861` 又作“尖刺”，与普通正文裁决不一致；其余原清单正文已落地 | 已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未落地：crystal echidna `descript/zh/monsters.txt:838` 的“尖刺”及 Barbs `descript/zh/status.txt:174-175` 的“刺”仍未依原清单统一 |
| status\|Barbs 短标签 | 不适用原清单替换：D-C-098 明确保留“尖刺” | 不适用原清单替换：D-C-098 明确保留“尖刺” |
| noxious fumes | 已落地：`cad4bcba74`，两处法术与教程为“毒烟” | 已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未落地：`descript/zh/spells.txt:850` 的“有害烟雾”、`:921` 的“有毒烟雾”、`descript/zh/tutorial.txt:502` 的“有毒气体”仍指同一 noxious 云 |
| dazed/daze | S1 已更正，已落地：PR #306（merge `b1c7970985`，目标 `chn-0.34.1-base`；原候选 `codex/dc096-assets-stable @ fd8510c7b0`）。`You break out of your daze.` 原属本组的归类已撤回，实际按 DUR_MESMERISED 译为迷魂结束；原核销记录保留：已落地：PR #306（merge `b1c7970985`，目标 `chn-0.34.1-base`；原候选 `codex/dc096-assets-stable @ 7dd24f4788`）。本轮补齐 Cacophony、burstshroom 正文；历史核对：已落地：`cad4bcba74` 的共享消息为“眩晕” | S1 已更正，已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ 39adbcc247`）。`You break out of your daze.` 原属本组的归类已撤回，实际按 DUR_MESMERISED 译为迷魂结束；原核销记录保留：已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未完全落地：`source.txt:4712` 孢子仍为“晕头转向”、`:18539` 与 `:22214` 仍为“恍惚”（均位于 i18n/zh）；已统一项如 `6a3a393828` 的 snaps out 消息、`cb70b86b73` 的诱变能量消息不能代表整组完成 |
| travel exclusion | 已落地：`cad4bcba74` | 已落地：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未完全落地：部分“禁区”已由 `4486e1fadd` 落地；`i18n/zh/source.txt:7963`、`:43768` 仍作“被标记为排除／已排除”。原 `%d %sexclusion%s` 键已不在当前 catalog，不再按旧身份替换 |
| ambrosia 及状态 | 已落地：普通效果 `cad4bcba74`；短标签按后续 D-C-107 由 `6c55448ad1` 落为“神食酣醉” | 已落地：`85be0be893`，原清单普通效果与状态均已更新；不改一般传说中的 ambrosial nectar |
| aptitude 及训练成本完整分句 | 已落地：`cad4bcba74`，含完整零资质、零级到一级的基准 | 已落地（部分旧归因已撤回，见下文“本轮落地、保留与撤回”）：PR #305（merge `5417df71b3`，目标 `chn-trunk`；原候选 `codex/dc096-assets-trunk @ ec08132481`）。历史核对：未完全落地：技能参数 `d323624b33` 已为“资质”；`i18n/zh/source.txt:43390` 仍为“能力倾向表”，`:43597` 仍以“相对于当前”截断基准分句 |
| 歌曲题名 A Whiter Shade of Pale | 不适用：本线没有 `A hide-covered altar of Uskayaw` 引文条目 | 已落地：`fe475db827`，采用《更淡的苍白》；One of Us Cannot Be Wrong 按原决定无需修改 |
| ley line（Dragon Veins 正文） | 不适用：本线没有 Dragon Veins 条目 | 已落地：`fe475db827`，使用“元素能量地脉” |

前轮核销备注（保留为历史，不代表本轮落地状态）：

> 另外，针对 daze 词根的有限核对发现 trunk 的
> `descript/zh/status.txt:836`（Cacophony）与 `descript/zh/monsters.txt:3166`
> （burstshroom）仍把英文 daze 写成“晕眩”，一并留给维护者决定。
> `status.txt:183` 的“晕头转向”对应 Vertigo，不计作 dazed 残留；其他恐惧、
> 普通恍惚或威慑语境也不按中文近似词自动归类。本轮不修复以上资产。



##### 本轮落地、保留与撤回

本轮基线为 trunk `3a96644ecd`、stable `51f8033c96`。表内“历史核对”
保留前轮证据及原候选提交。本轮修复已分别落地：trunk 经 PR #305
（merge `5417df71b3`）进入 `chn-trunk`，stable 经 PR #306
（merge `b1c7970985`）进入 `chn-0.34.1-base`。

- piety 的捐赠数值修为“虔诚值”；实际 `NOTE_PIETY_RANK` 在 trunk 通过
  `notes.cc` 的 `C_("piety note", "Reached %1$s piety under %2$s")` 完整模板
  显示，星号表示等级，本轮将该模板修为“虔诚等级”。stable 的旧拼接已正确，保留。
- 撤回把旧 `" piety under "` 片段当作 trunk 当前 Notes 显示的归因：该片段已被
  完整上下文模板替代，旧 catalog 内容不改。也撤回把旧 `Invocations` 神器描述
  当作当前消耗参数显示的归因：`art-data.txt` 现用 `divine abilities` 完整键，
  其现译已含“虔诚值”；旧键及只验证旧键的测试保留，不重写历史数据。
- 撤回对 trunk 技能训练成本现行提示“截断”的归因：`hints_skill_costs_info()`
  已查询 `HINT_SKILL_COSTS`，`descript/zh/hints.txt` 在 `d9ad868a30` 已完整写出
  “以资质为零的技能从零级升到一级所需的经验值为基准”。旧 SourceDB 镜像保留；
  本轮只把仍由 `command.cc` 消费的完整帮助模板中的“能力倾向表”改为“资质表”。
- crystal echidna 的英文体表 `spiny` 保留“多刺”，只修投掷的 `barbs` 为“倒刺”；
  Barbs 正文的移动伤害和短暂停留移除条件均保留。`status|Barbs → 尖刺` 的
  D-C-098 短标签例外不变。
- Cacophony 与 burstshroom 的英文均明确使用 daze；stable 也有同一条目及同样的
  “晕眩”残留，因此按同裁决范围一并修为“眩晕”。不改其他分句，不将 Vertigo、
  其他机制的威慑或普通恍惚并入 dazed。固定“变异凝视”、一般人物魔法天赋、
  一般“虔诚的信徒”、ambrosial nectar 与毒气的语境边界保持。
- 资产清零后，两线一致启用 fog 的 `reject=致变雾气／变异雾气` 与 glow 的
  `reject=变异光芒`。其余组不新增标记：piety 有资源／星级／一般叙述之分，barbs
  有短标签例外；travel exclusion 与 excluded 的英文形式不等价于单一 glossary
  词组，aptitude 与 daze 也不以本轮未逐项批准的中文近似词推导全局拒绝规则。
  旧 catalog 镜像保留不等于现行译文缺口，零命中也不代表全库术语完整。



##### S1：迷魂结束消息的语境误分类（已更正）

原 Deferred asset changes 将 `You break out of your daze.` 归入 daze、建议改成
“眩晕”，属于语境误分类；上述原条目及核销记录已标“已更正”并保留。
实际两线都只有 `duration-data.h` 的 `DUR_MESMERISED` 使用此 SourceDB 键：
stable 的结束定义带 `you.clear_beholders()` 回调，经 `player-reacts.cc` 的
通用结束消息显示路径翻译；trunk 在清除 beholders 后直接输出同一键。
没有其他机制共享该键，因此不新增 `C_()`，不改英文键、C++ 行为或状态身份。

两线均将“你从眩晕中清醒过来。”改为“你摆脱了迷魂。”，按现行
`Mesmerise → 迷魂` 处理。stable 的同源误归类在 `cad4bcba74` 前即已存在，
一并更正。`You snap out of the daze.` 则在 `player.cc` 的 `DUR_DAZED`
恢复分支使用，继续为“你从眩晕中清醒过来。”，不受本次改动影响。
glossary 的 dazed 备注将含混的“催眠相关描述”最小澄清为 Dazed 机制描述，
显式排除 `DUR_MESMERISED`；不改变 Mesmerise 法术对其他生物造成 daze 的说明。

本次 S1 资产已落地：trunk 经 PR #305（merge `5417df71b3`）进入
`chn-trunk`，stable 经 PR #306（merge `b1c7970985`）进入
`chn-0.34.1-base`。原候选提交保留：trunk
`codex/dc096-assets-trunk @ 39adbcc247`、stable
`codex/dc096-assets-stable @ fd8510c7b0`。
S2、S3 不在本次增量范围。



##### 2026-11-12 适用性回查与 D05 更正

本轮仅回查冻结探针：46 个逻辑探针、两线共 92 张证据卡，原始结论为
保留 76／不适用 12／证据不足 4。独立复审后，D05 `%s trance deepens.`
（两线各一张卡）升级为确认问题；D06 `%s is mesmerised by %s!` 保留
“被…迷住了”，因其交代施法者与原因，且与玩家侧消息平行。新增更正 1
（D05，一个两线同源问题）；玩家侧“迷住／迷魂”用词统一建议不在本轮处理。

**D05 已更正**：`mon-cast.cc` 的 `_mesmerise_los` 在怪物已有
`ENCH_DAZED` 时输出该消息，随后延长同一附魔的时长。`%s` 实参为
`mons->name(DESC_ITS)`，中文所有格模板自带“的”，故将
“%s恍惚状态加深了。”改为“%s眩晕加深了。”，实际显示“X的眩晕加深了。”。
该状态的 `MB_DAZED` 显示链、`dazed monstatus` 说明及结束消息都对应眩晕；
旧“一般恍惚不全局替换”的例外不能用于此处明确的状态延长消息。
原记录及阶段 B 的证据不足结论保留为历史，更正不回写冻结样本。
glossary 仅补明此 trance 消息的机制作用域，仍保留一般恍惚、其他机制及
`DUR_MESMERISED` 迷魂结束消息的边界。不新增全局 `reject=`，不改英文键。

稳定线 P03／D08 为翻译覆盖缺口，不属于本决定的误分类后果，本轮不改。
本次仅覆盖冻结探针；独立复审另列的 10 条未成卡同源字符串现译符合机制，
供下次回查补入，不计入本轮 92 张卡或本轮逐项覆盖证明。

两线均归档原始风险报告与冻结清单，见
[回查归档](archive/dc096-anchoring-review-2026-11-12/README.md)。
本轮 D05 为当前分支的待合并修正，不将候选写成已落地。


---

### D-C-097 — Issue #147 B0-3 glossary 归属与检查边界

- **Type**: C — Glossary scope correction and label ruling
- **Status**: active
- **Date**: 2026-10-07
- **Source / scope**: 按维护者要求先同步 `claude/trunk-zh`，同步提交
  `d31477e0a5`。核对 item-term CI 诊断、当前 catalog、TextDB 数据与显示调用。
  只修改 glossary、导出和本记录，不编辑译文资产或检查器。
- **Table ownership**: 复用唯一的现有 `domain:core` 区段，把 40 个随机命名
  组件整体移到“新增随机命名组件”表（包含已命中的 deep 与历史兼容的
  Apeoromancy）；encumbrance rating 移到“界面机制参数”表。
  六个仅用于神器传说的名字／材料 Hana、Zmysua、Yntzoia、Fimbulwinter、
  Carina、coolibah 移到 core 的“神器传说专名与材料”表：它们是英文
  `unrand.txt` 正文的组成词，不是独立的物品显示查找键。
  共调整 47 个词条的领域归属，所有 EN/ZH 及已有来源备注保留。
  随机命名组件实际由 randname、rand_arm、rand_wpn、randbook、gizmo、
  colourname 等 TextDB 提供，不要求独立存在于 source.txt。
  不新增领域标记，不重复插入 domain，不改变导出器的领域白名单。
- **Items retained**: 新物品、完整神器名与铭文／特效标签继续留在 items，
  缺失的 catalog 键仍由其负责译者补。Mist 原来误混入随机命名表，现移回
  固定神器表；`art-data.txt` 的 ghost crab claws 使用 `INSCRIP: Mist`，
  与普通 mist 药水片段不同，定稿“幽魂雾”保持有效。
- **Apostate choice**: items 里的 Apostate 保持“叛教”。`art-data.txt:2107`
  为 Forgewarden 胸甲的 `INSCRIP: Apostate`，`:2116` 为同名 DESCRIP
  标签，描述穿戴时降低虔诚值、后续获取仅为正常速率的四分之三。
  `describe.cc` 的 `_randart_propnames` 通过 `T_(entry->inscrip)` 显示它。
  本处是装备铭文／属性标签，不是在命名一个叛教的人，“叛教者”不作为
  本属性的译名；本次不为迎合既有 catalog 更改已定稿术语。
  当前 `source.txt:14036` 的 Apostate 键译文（`:14037`）为“叛教者”，
  留给 catalog 译者处理。另需保留人物称号的语境：`skills.cc:124`
  的祈神技能称号及 `describe-god.cc:191` 的比欧弗信徒称号也使用此英文词，
  指人时“叛教者”正确。比欧弗称号已经由 `C_("god title", ...)` 查找；
  catalog／A3 应核对各显示路径的上下文，避免修铭文时损坏人物称号。
- **Literal parentheses**: 未找到能表示“全角括号属于译名本身”并得到当前
  导出器与检查器共同支持的既有写法。Markdown 的反引号会被导出器
  `clean_cell` 去掉；既有 `\|` 仅表示源语键中的字面管道符，不表示括号。
  `check_glossary_terms.py:37` 不区分作用域，直接剥除末尾 `（…）`；现有
  `test_strips_context_labels_from_allowed_targets` 只验证语境括注剥除，
  没有字面括号的标记或保留约定。
  四个 Dragon Vein (Fire/Ice/Air/Earth) 保持“龙脉（火／冰／气／土）”的
  已定稿字面括号，各译名不变，不自造转义、不替换标点、不改资产。
  交 A3 修工具，需同时保留真正语境注释的已有行为。
  当前误报位置为 `source.txt:17654`、`:17657`、`:17660`、`:17663`；
  四条实际译文均符合 glossary，不作为翻译缺陷转交译者。
- **Remaining catalog work**: 本候选 `check_item_terms.py` 仍退出 1：
  34 个缺键（第 2 类，见下表）及 Apostate 的一处已裁决待修不一致。
  已消除所有误把本次非 catalog 术语纳入 items 的失败；资产不可写的
  边界下，不声称已经达到“只剩第 2 类失败”。待 catalog 译者修订
  Apostate 后，预期只剩以下 34 个缺键。

| 缺失的 catalog 英文键 | 定稿中文 |
|----|----|
| `potion of mist` | 雾药水 |
| `potion full name\|mist` | 雾 |
| `partisan of Prune` | 梅干阔头枪 |
| `amulet of Tranquility` | 宁静项链 |
| `swamp witch's dragon scales` | 沼泽女巫龙鳞甲 |
| `athame "Fimbulwinter"` | 仪式匕首"芬布尔之冬" |
| `fire dragon occultist's scales` | 火龙神秘学者鳞甲 |
| `ice dragon arcanist's scales` | 冰龙奥术师鳞甲 |
| `giant spiked club "Carina at Dusk"` | 巨刺棍"暮色船底座" |
| `coolibah bardiche` | 库利巴木长柄斧 |
| `staff of Five Virtues` | 五德杖 |
| `Stagehand's Sword` | 舞台工之剑 |
| `Hana's Scimitar` | 哈娜之弯刀 |
| `arcane splint mail` | 奥术条板甲 |
| `bone scales` | 骨鳞甲 |
| `Forgewarden's cuirass` | 锻炉守卫胸甲 |
| `ghost crab claws` | 幽灵螃蟹爪 |
| `RageSunder` | 怒裂 |
| `Salvo` | 齐射 |
| `TrickPois` | 诡毒 |
| `IceDoom` | 寒冰厄运 |
| `FireExpos` | 火焰暴露 |
| `FireWiz` | 火焰施法辅助 |
| `IceExpos` | 寒冰暴露 |
| `IceWiz` | 寒冰施法辅助 |
| `ShootingStar` | 流星 |
| `ConstrDrown` | 束缚溺水 |
| `ConstrBog` | 束缚毒沼 |
| `VirtueSH` | 五德格挡 |
| `VirtueRefl` | 五德反射 |
| `DevInvis` | 诡诈隐形 |
| `ValArchmagi` | 勇武大法师 |
| `^Dim` | 卸下削弱法术 |
| `Mist` | 幽魂雾 |

- **Supersedes / narrows**: 只调整 D-C-095、D-C-096 相关词条的领域归属；
  Apostate 与四个 Dragon Vein 译名继续有效，不改写既有裁决正文。
- **Affected files**: `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`。

---

### D-C-098 — Issue #147 B0-4 共享 catalog 键对齐与补登记

- **Type**: C — Shared-key constraint and catalog terminology ruling
- **Status**: active
- **Date**: 2026-10-07
- **Source / scope**: 同步提交 `7ad933c9fb`；B1 source 第二轮报告的
  “glossary未收录／待裁决词”一节。逐项对照当前 catalog、形态 YAML、
  显示调用与已有 glossary。只修改 glossary、既有脚本导出和本记录；
  不改代码、不引入新上下文键、不改任何翻译资产。
- **Shared catalog keys**:
  - `Apostate` 对齐稳定版既定“叛教者”。神祇等级称号、祈神技能称号及
    trunk Forgewarden 胸甲铭文使用同一 catalog 词，当前无独立铭文上下文。
    虽然胸甲这里是属性标签，本次迁移为最小改动采用共享键译文，
    不单独要求铭文“叛教”，不再要求 catalog 译者改动该共享条目。
  - `bound `（末尾含一个 ASCII 空格）的物品前缀对齐稳定版既定“束缚”。
    item-name.cc 的物品命名和 mon-info.cc 的显示共用此键。
    不要求前缀“束缚的”；D-C-095 相应前缀文字及 glossary 同步改为“束缚”。
    括注“（已束缚）”、菜单／费用“已束缚物品”保持有效。
  - B0-5：ghost crab claws 的 `Mist` 铭文／说明标签与稳定版 `mist → 雾`
    经 database.cc 的大小写不敏感 SourceDB 查找共用同一运行时身份，
    因而沿用“雾”，取代 D-C-095 的“幽魂雾”；glossary items 行以实际
    catalog 键 `mist` 登记，备注保留 `Mist` 标签身份。
  - B0-6：`spark swarm` 沿用稳定版 D（`d1a7d2d36b`）已有共享键的
    “火花群”，取代 D-C-095 的“火星群”；新变异正文／消息的“火星与余烬”
    是现象描述，未用作名称，保持有效。
  - B0-6 全量核对同时对齐以下本次新登记的共享键；既有 catalog 保持不变：

    | EN | 原 glossary | 共享键定稿 |
    |----|-------------|------------|
    | -Swift | 缓步 | -迅捷 |
    | Repeat Exegesis | 再次释经 | 重复释经 |
    | cursed | 被诅咒 | 诅咒的 |
    | Bolster | 强化体魄 | 强化 |
    | Elementalist / elementalist | 元素使 | 元素师 |
    | roaming sludgefish | 游荡泥浆鱼 | 游荡泥鱼 |
    | `status\|Barbs` | 倒刺 | 尖刺 |
    | `status\|ambrosia-drunk` | 神食酣醉 | 仙酒醉 |
    | Bolt of Antimagic | 反魔法箭 | 反魔箭 |
    | Bound item | 已束缚物品 | 绑定物品 |

    表中两项状态标签限定 D-C-096 的原裁决；普通 barbs → 倒刺、
    ambrosia → 神食仍有效。`Bound item` 是 describe-god.cc 的神祇详情页
    独立键；菜单／能力费用的 `, Bound item`、`One bound item` 仍使用
    “已束缚物品”词根。Elementalist、Bolt of Antimagic 大小写变体在
    SourceDB 中共用身份，不能分别定稿；完整能力名／职业名各依其独立键。
    `Jade`、`Vapour` 有独立的 `status|Jade → 玉晶`、
    `status|Vapour → 汽雾`，不套用普通材料 jade 或 vapour 的共享译文。
    此补充取代 D-C-095 对表内单独键的译名，不改已有译文资产。
    D-C-096 Scope split 已明确延后稳定线处理的 mutagenic fog 继续保留
    新术语“诱变雾气”及共享旧条目“致变雾气”的已知暂时不一致。
  - **Optional follow-up**: 将来若需要铭文与人物称号，或物品前缀与其他
    bound 用法分别译为不同措辞，应先在代码显示调用中引入明确的上下文键，
    再由 catalog 译者填充并验证各语境。本次不实施此可选改进。
- **B0-5 lookup alignment**: `potion of mist → 雾药水` 移至 core 的组合
  显示名说明；完整英文名用于 TextDB／协议查找，当前中文显示由
  item-name.cc 的 `T_("mist")` 与 `T_("potion")` 拼接，不要求 catalog
  存在完整键。items 中 `potion full name|mist → 雾` 保持不变，待 A3
  把相邻药水一致的上下文调用应用到 POT_MIST 后，由 catalog 译者补键。
- **Enumeration / registration**: 报告清单展开共有 136 项：134 项命名／
  标签／参数术语逐项登记，2 项完整说明句不另立术语。初始清单没有
  与既有导出表完全相同的英文术语键；近似词根沿用而非覆盖旧条目。
  134 项按域分配：core 4、items 1、combat 7、magic 53、skills 1、
  species 1、monsters 2、unique-monsters 1、mutations 64。
  只有 Archery 是本批物品 catalog 标签，归 items；形态名和伤害表标签
  归 magic，形态 fakemuts／badmuts 的伪变异标签归 mutations，
  不因为它们出现在护符数据中而放进 items，也不声称伪变异是可遗传突变。
- **Accepted pending choices**:
  - Distill rate → 凝雾速率：FormMistmane 的 get_effect_chance 用作
    雾药水凝制速率，describe.cc 将其显示为该标签；保留凝雾意象。
    “聚雾速率”偏重收集，“制雾速率”更笼统，本次沿用已写入 catalog 的
    “凝雾速率”，不添加原文没有的每回合／百分比单位。
  - psychic force → 精神冲击：fineff.cc 的 psychokinetic burst 用于
    击退原因，并可使敌对角色混乱；“冲击”表达这一效果，
    不把普通攻击效果冒充独立法术标题。
  - Orcataur → 兽人马：保留 orc 与 -taur 的合成意象，作为 Beogh 的种族
    称呼；不取代 Gale Centaur 正式名“疾风半人马”。
  - lonesome duellist → 孤高决斗者：沿用共享旧 duelist 消息的称号，
    本次仅登记词根，不重写稳定版共享消息。Yara's Duellist Academy →
    亚拉的决斗学院，沿用 Yara 法术名的“亚拉”；旧 Duelist 拼写只保留兼容。
  - 微光飞镖、能量涌流及四种龙脉射线沿用 catalog，攻击显示名与
    Dragon Vein（元素）的法术名分别登记；水灵、刀刃、蜂巢等形态短名
    与对应派生长名同根。Scarab 保留短名“甲虫”，不把短名扩大成
    完整形体描述“太阳圣甲虫”；Quill 形态的“刺毛”是身体特征，
    不据此重命名已经定稿的“棘刺护符”。
  - 2026-12-10 trunk A 档复核（P2-C01）：`fungus-form` 对齐状态灯“真菌”，
    将本轮登记的“菌类形态”更新为“真菌形态”。
  - gift timeout → 神赐等待计数、base skill target → 基础技能目标，
    以及 lonesome duellist 都是在完整 catalog 消息中出现的组成术语，
    不是缺失的同名独立键。等待计数只确认 0–255 的值域；技能目标
    表示未计加成的原始技能等级目标，不改成经验值或当前有效等级。
- **Complete-sentence exclusions**: 以下两项实际译文与报告一致，说明完整，
  保留在 catalog，不作为 glossary 中独立的命名术语：
  `You are susceptible to poisons. (rPois-)`；
  `You are highly resistant to most damage types. (rF++, rC++, rN+++, rElec, rCorr)`。
  对应标签 poison vulnerability 与 highly resistant 已另行定稿；
  不在术语表重复承载完整说明句，抵抗标记也不改写。
- **Catalog revision handoff**: 其余 128 个命名／参数项沿用现有用词；
  以下 6 项登记为本次建议／定稿译法，由 catalog 负责译者修改。
  行号只对应同步点 `7ad933c9fb`，执行时须重新按英文键定位。

| catalog 键 | 现译 | 定稿／建议修订 | 译文位置（本轮同步点） | 依据 |
|----|----|----|----|----|
| `ice wizardry` | 冰系施法强化 | 寒冰施法辅助 | `crawl-ref/source/dat/i18n/zh/source.txt:25187` | 与 IceWiz 同根，降低施法难度，不表示法术威力增强 |
| `fire wizardry` | 火系施法强化 | 火焰施法辅助 | `crawl-ref/source/dat/i18n/zh/source.txt:25421` | 与 FireWiz 同根，降低施法难度，不表示法术威力增强 |
| `unshakeable will` | 坚韧意志 | 意志不可动摇 | `crawl-ref/source/dat/i18n/zh/source.txt:25238` | 保留 unshakeable 的绝对强度，不弱化为普通坚韧 |
| `highly resistant` | 强效抗性 | 高抗性 | `crawl-ref/source/dat/i18n/zh/source.txt:25571` | 表示多种伤害抗性较高，不套用 Might 的“强效”词根 |
| `bat form` | 蝙蝠变形 | 蝠群变形 | `crawl-ref/source/dat/i18n/zh/source.txt:25469` | vampire fakemut 的说明明确变成一群蝙蝠，复用 batswarm-form 的蝠群词根 |
| `sun companion` | 太阳伴侣 | 太阳伙伴 | `crawl-ref/source/dat/i18n/zh/source.txt:25403` | 指随身的太阳热球／余烬伙伴，companion 不增加伴侣的情爱关系 |

- **Supersedes / narrows**: 取代 D-C-097 的 Apostate 铭文译法及该键待修要求；
  D-C-097 的表格归属、历史缺键清单和括号工具问题不因此被撤回。
  D-C-095 仅 bound 长名前缀改为“束缚”；其他绑定用语、
  D-C-096 的稳定线先修／前向合并规则，以及四个龙脉括号译名保持有效。
- **Affected files**: `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`。

---

### D-B-023 — lance 神器类型与 Wyrmbane 专名（2026-10-31）

- **Status**: active
- **Source**: 用户于 2026-10-31 确认；从 stable PR #194 移植，在 PR #197 的 trunk 同步基点上适配。
- **裁决**：神器武器类型 `lance` 译为“骑枪”，基础武器 `spear` 保留“长矛”；应用到名称、战斗消息、描述和动作统计。
- **边界**：不改 Force Lance 法术（力量之矛）、`lance of force` 投射物、living force lance 等魔法语境。
- **专名**：原 glossary 未登记 Wyrmbane，沿用神器名称键既有的“屠龙者”；统一名称、消息和描述，弃用“斩龙剑”。Margery 的称号“the Dragonslayer”也译为“屠龙者”，与神器指称不同，属于有意保留的同名（`dat/database/zh/montitle.txt:204`）。
- **同步**：`docs/glossary.md`、导出的 `docs/glossary.utf8`、ZH source 与 unrand；英文键不变。

### D-C-100 — GENDER_NEUTRAL 单数人物代词（2026-10-31）

- **Status**: active
- **Source**: 用户于 2026-10-31 确认；从 stable PR #194 移植，在 PR #197 的 trunk 同步基点上适配。
- **裁决**：`pronoun subject|they`、`pronoun possessive|their`、`pronoun reflexive|themself`、`pronoun object|them` 分别译为“他／他的／他自己／他”。
- **依据**：trunk 有 15 种带 `M_GENDER_NEUTRAL` 标记的有名单体；随机性别来源包括先祖本身的初始性别（`religion.cc:1763`）、Hellbinder／Cloud Mage／Headmaster（`mon-place.cc:1180`）、兽人使徒（`mon-util.cc:3003`）和 Gozag 的店主（`god-abil.cc:3821`）。先祖还允许玩家选择“neither”。这些来源均指单个人物，没有真正的复数来源。
- **边界**：只改四个 ZH 上下文键；EN singular they、性别枚举、存档身份保持不变。结构化怪物消息既有的独立所有格“其”不在此次四键变更范围内。
- **先祖**：移除 `f65f953761` 在 `monster::pronoun` 和 `monster_info::pronoun` 中加入的 ZH 中性先祖转 `GENDER_NEUTER` 映射。该显示转换原为避开旧的复数译文；四键采用单数后理由已不存在，显示直接使用存储的 `GENDER_NEUTRAL`。EN singular they 与存档性别身份不变，保留 trunk 既有的 ZH 先祖 `pronoun_plurality()` 行为。
- **历史注释**：`mon-cast.cc::_localized_zh_actor_possessive_pronoun` 保留的旧注释所述“中文代词表使用复数、非 unique 中性人物可能为复数”已不适用；当前中性来源均为单体，`pronoun_plurality()` 的 true 表示英文 singular-they 的一致关系，不代表多个对象。


---

### D-C-101 — 学派全称与法术列表简称统一（2026-11-01）

- **Status**: active
- **Source**: 用户确认全称统一为“××系”，法术列表使用两字简称。
- **裁决**：现行学派及对应技能统一为咒法系、诅咒系、召唤系、死灵系、传送系、锻造系、火焰系、寒冰系、空气系、大地系、炼金系。已学法术和法术库列表复用既有两字简称；法术详情仍用全称。此项更新 D-C-001 对相关技能的旧译法。
- **实现边界**：学派全称使用 `spell school` 上下文；普通元素词、英文解析与数据库键保持独立。书名、法杖类型名、职业名、泛指技艺的叙述以及已移除学派、非学派技能不做机械替换。
- **法术详情**：防御行使用护甲、闪避、盾牌格挡；抗性行使用意志力及各抗性全称。以独立上下文保留紧凑面板的原有缩写；AC 50% 表示减伤效果减半，AC x3 表示三次独立护甲减伤判定，保留冰爆等条件。
- **关联修订**：闪避说明中的 enchantments 改为“须用意志力抵抗的魔法效果”；它是绕过闪避的机制分类，包括传送系的放逐，不能缩窄为诅咒系效果。保留爆炸这一独立例外。

### D-C-102 — 能力与变异名称的机制消歧（2026-11-01）

- **Status**: active
- **Source**: 能力及变异完整正文、`Ability_List`、`mutation-data.h` 与对应技能资质／衰竭恢复消费者复审。
- **裁决**：`unskilled` 用“资质欠佳”，表示技能资质降低而非没有技能；`persistent drain` 用“持久衰竭”，指通过经验恢复生命值上限衰竭的速度减慢，不改变常规生命回复速度。
- **能力**：`Sacrifice Love` 用“献祭爱”，其友好关系限制不局限爱情。现行先祖职业选择 `Ancestor Life: Knight/Hexer` 分别用“先祖生涯：骑士／诅咒师”，与已审定的元素师共用“生涯”；这些能力回忆先祖生前身份，不是调整生命值。
- **范围**：只适用于这些独立名称及其直接说明；不机械替换一般生命、爱情、技能或衰竭文本。旧 Battlemage 兼容身份仍按 D-C-095 保留，恢复时连同其名称和正文复审。地狱分支专名留给完整世界名称依赖组裁决。

### D-C-103 — 四个地狱领域的跨界面专名统一（2026-11-01）

- **Status**: active
- **Source**: 分支、入口出口、领主与巨蛇变体、毁灭能力及变异、关联怪物叙事、神器、书名作者和具名台词的完整依赖组审查；独立复核区分身份不一致与翻译偏好。
- **裁决**：游戏领域 `Gehenna → 欣嫩谷`、`Cocytus → 悲叹河`、`Tartarus → 塔尔塔罗斯`、`Dis → 迪斯`；`the Iron City of Dis → 迪斯铁城`，单独的 `Iron City → 铁城`。领主、入口、法术和分支显示使用可互相辨认的词根。火焚谷、冰封湖和铁城等旧主题名并非各自错误；此次解决同一游戏身份跨界面无解释地换名的问题。
- **描述保真**：地名不代替地貌与力量说明；灰烬谷地、极寒荒原、腐朽冥界，以及烈火、寒冰、哀叹各自保留。悲叹河可显化为“这一地狱领域”，不承诺地图必为河道。`fourth Hell` 为第四座地狱领域而非第四层。
- **关联实体**：Dis 分支限定的地狱巨蛇与吐息统一用“迪斯”，替代 D-C-018 的“铁城”限定根；共同基础名仍是地狱巨蛇。随机书名作者 Asmodeus 与现行人物名统一阿斯摩蒂斯。Guardian、Lord、Queen 等头衔保持各自含义；Asmodeus 的 prince 不因统治者语境被推断必有或必无父王，原王子称谓保留。
- **精确例外**：`dat/descript/zh/quotes.txt` 的 `cacodemon` 中“科塞特斯河”与 `titan` 中“塔耳塔罗斯”保留文学语境，不声称已核定某出版译本；`dispater` 中 Dis pater 指人物而非城市，保持迪斯帕特。无地名的 `tartarus` 引文不因键名添加地名。这些例外不扩展为所有引文或游戏人物的自由换名许可。
- **实现边界**：英文 TextDB 查询键、Lua 比较值、枚举、地图身份及保存内容保持英文；显示端翻译。通用 Hell/Hells、普通地狱与同形假命中不机械替换。历史兼容巨蛇吐息保留当前值，恢复时重审。

## Quick Reference: All Decision IDs

| ID | Entity | Choice | Status |
|----|--------|--------|--------|
| D-A-001 | Sif Muna | 西芙·穆娜 | active — all ✅ |
| D-A-002 | Trog | 特洛格 | active — all ✅ |
| D-A-003 | Kikubaaqudgha | 奇库巴库哈 | active — all ✅ |
| D-A-004 | Nemelex Xobeh · | U+00B7 | active — all ✅ |
| D-A-005 | Vehumet | 维胡梅特 | active — all ✅ |
| D-A-006 | The Shining One | 光辉者 | active — all ✅ |
| D-A-032 | cane toad | 海蟾蜍 | active ✅ |
| D-A-033 | polter- root | 骚灵系 | active ✅ |
| D-A-034 | cacodemon | 恶灵恶魔 | active ✅ |
| D-A-035 | fiend | 邪魔（统一） | active ✅ |
| D-A-036 | vampire | 吸血鬼（基名统一） | active ✅ |
| D-A-037 | skeleton | 骷髅（基名统一） | active ✅ |
| D-A-038 | wraith | 幽魂（统一） | active ✅ |
| D-B-012 | Orb naming | X之球（标准模式） | active ✅ |
| D-B-001 | Brand genitive | 之 | active |
| D-B-002 | List separators | 、+ 和 | active |
| D-B-003 | article_a | skip in ZH | active |
| D-B-004 | conj_verb | disable in ZH | active |
| D-B-005 | Plural marking | remove in ZH | active |
| D-B-006 | Adverb position | before verb | active |
| D-B-007 | spell_title() → DB key | use English | active |
| D-B-008 | Descript mechanics parity | ZH must match EN | active |
| D-B-009 | @keyword@ integrity | must resolve at runtime | active |
| D-B-010 | EN change → ZH review | flag on version drift | active |
| D-B-011 | Tool function language guard | must guard return values | active |
| D-B-013 | Item naming structural patterns | ZH patterns for all categories | active |
| D-B-014 | Item base name translation style | 类+型, 种族之刃, X龙鳞甲 | active |
| D-B-015 | Demon/Sacred/Eudemon prefix | 恶魔/善灵/神圣 | active |
| D-B-016 | Weapon brand dictionary | full ZH table (29 brands) | active |
| D-B-019 | Barding → 马铠 | 马铠 | active ✅ |
| D-B-020 | Item and ego name review | 390 identities; current/internal fixes | active |
| D-B-021 | Extended item/unrand/gizmo review | fixed identities, finite components and descriptions | active |
| D-B-022 | Potion of Might | 力量药水（药水名称上下文） | active |
| D-B-023 | lance / Wyrmbane | 骑枪 / 屠龙者；spear 保留长矛 | active |
| D-C-001 | Skill titles | 216 items | active |
| D-C-002 | Spell names | 6 fixes | active |
| D-C-003 | Item base names | ~200 items | active — all ✅ |
| D-C-004 | Portal .des | ~40 messages | active — all ✅ |
| D-C-005 | Monster YAML names | 489 entries → 100% coverage | active ✅ |
| D-C-006 | Lightning Rod (item / god title) | 物品雷击杖；称号避雷针 | active ✅ |
| D-A-039 | Felid (player species) | 猫 | active ✅ |
| D-A-040 | Octopode (player species) | 章鱼 | active ✅ |
| D-A-041 | non-unique monster display names and quote exceptions | 术士 / 巨鳄龟 / 乱流 / 丧尸 | active ✅ |
| D-A-042 | Dispersal | 空间驱离 | active ✅ |
| D-A-043 | Mesmerise | 迷魂 | active ✅ |
| D-A-044 | Arena | 竞技场 | active ✅ |
| D-A-045 | Gauntlet | 试炼场 | active ✅ |
| D-A-046 | Pandemonium / Pandemonium lord | 万魔殿 / 万魔殿领主 | active ✅ |
| D-A-047 | Repel Missiles | 排斥飞弹 | active ✅ |
| D-A-048 | Erebora / Ereborans | 埃雷博拉 / 埃雷博拉人 | active ✅ |
| D-A-049 | Zonguldrok | 宗古德洛克 | active ✅ |
| D-A-050 | lajatang | 双头杖 | active ✅ |
| D-A-052 | Evocations | 魔力释放（技能名） | active ✅ |
| D-D-005 | defensive status Blood | 血甲 | active ✅ |
| D-C-007 | Spell name revision — Bolt 系列去"之" | 6 fixes | active |
| D-C-008 | Spell name revision — Cloud 重名拆分 | 2 fixes | active |
| D-C-009 | Spell name revision — Call 系列统一"呼唤" | 5 fixes | active |
| D-C-010 | Spell name revision — 杂项 | 11 fixes | active |
| D-C-011 | Spell name revision — 新增缺失法术 | 12 new entries | active |
| D-C-012 | Spell name revision — 元素召唤统一 | 3 fixes | active |
| D-C-013 | Spell name revision — Blink 系列 | 4 fixes；8 current + 1 axed compatibility | active |
| D-C-014 | Spell name revision — Bolt 系列 | 2 fixes；16 current + 3 axed compatibility | active |
| D-C-015 | Spell name review — Cloud 后缀系列 | 8 current + 5 axed compatibility；4 description fixes | active |
| D-C-016 | Spell name review — Call 词形系列 | 1 fix；10 current；7 description fixes | active |
| D-C-017 | Spell name review — Summon 词形系列 | 8 fixes；34 current + 8 axed compatibility | active |
| D-C-018 | Spell name review — Breath 词形系列 | 6 fixes；20 current + 2 axed compatibility | active |
| D-C-019 | Spell name review — Dart 词形系列 | 1 fix；2 current | active |
| D-C-020 | Spell name review — Shadow/Shadows 词形系列 | 12 current + 1 axed compatibility；10 description fixes | active |
| D-C-021 | Spell name review — Throw 词形系列 | 7 current + 1 axed compatibility；5 description fixes | active |
| D-C-022 | Spell name review — Beam 词形系列 | 2 current；1 description fix | active |
| D-C-023 | Spell name review — Gaze 词形系列 | 1 fix；7 current；7 description fixes | active |
| D-C-024 | Spell name review — Touch 词形系列 | 2 current；1 description fix | active |
| D-C-025 | Spell name review — Arrow 词形系列 | 4 current；4 description fixes | active |
| D-C-026 | Spell name review — Flame/Flames 词形系列 | 1 fix；7 current + 3 axed compatibility；2 description fixes | active |
| D-C-027 | Spell name review — Form 词形系列 | 6 axed compatibility | active |
| D-C-028 | Spell name review — Poison/Poisonous 词形系列 | 1 fix；5 current + 4 axed compatibility；2 description fixes | active |
| D-C-029 | Spell name review — Dispel 词形系列 | 2 current；2 description fixes | active |
| D-C-030 | Spell name review — Awaken 词形系列 | 4 current + 1 axed compatibility | active |
| D-C-031 | Spell name review — Maxwell's 专名系列 | 2 current；2 description fixes | active |
| D-C-032 | Spell name review — Forge 词形系列 | 4 current；4 description fixes | active |
| D-C-033 | Spell name review — Iskenderun's 专名系列 | 1 fix；2 current；2 description fixes | active |
| D-C-034 | Spell name review — Vhi's 专名系列 | 2 fixes；2 current；2 description fixes | active |
| D-C-035 | Spell name review — Cigotuvi's 专名系列 | 1 current + 2 axed compatibility；1 description fix | active |
| D-C-036 | Spell name review — Ozocubu's 专名系列 | 2 current | active |
| D-C-037 | Spell name review — Gell's 专名系列 | 2 current；1 related item description fix | active |
| D-C-038 | Spell name review — Borgnjor's 专名系列 | 1 fix；2 current；1 description fix | active |
| D-C-039 | Spell name review — Alistair's 专名系列 | 2 current；1 description clarification | active |
| D-C-040 | Spell name review — Eringya's 专名系列 | 2 current；1 description + 1 quote fix | active |
| D-C-041 | Spell name review — Nazja's 专名系列 | 2 current；2 description fixes | active |
| D-C-042 | Spell name review — Olgreb's 专名系列 | 1 current；1 wording fix | active |
| D-C-043 | Spell name review — Lehudib's 专名系列 | 1 current；1 wording fix | active |
| D-C-044 | Spell name review — 单成员专名批次 A | 4 current；1 description clarification | active |
| D-C-045 | Spell name review — 单成员专名批次 B | 5 current；4 description fixes | active |
| D-C-046 | Spell name review — Hoarfrost 词根系列 | 2 current；1 description retranslation | active |
| D-C-047 | Spell name review — Death's Door | 1 current；2 wording fixes | active |
| D-C-048 | Spell name review — Freeze/Freezing/Frozen 词形系列 | 4 current + 1 axed；1 rename + 2 description fixes | active |
| D-C-049 | Spell name review — Acid/Corrosive 词形系列 | 3 current；1 reused；no text fixes | active |
| D-C-050 | Spell name review — Frost/Rime/Chill 寒冷术语批次 | 4 current；1 rename + 2 description retranslations | active |
| D-C-051 | Spell name review — Permafrost Eruption | 1 current；1 description retranslation | active |
| D-C-052 | Spell name review — Lightning/Electricity/Thunder 元素系列 | 9 current + 1 axed；4 new + 6 reused；2 description fixes | active |
| D-C-053 | Spell name review — Glaciate/Iceblast/Hailstorm 寒冷术语批次 | 3 current；1 rename + 3 description fixes | active |
| D-C-054 | Spell name review — Fireball 词形系列 | 2 current + 1 axed；1 description fix | active |
| D-C-055 | Spell name review — Death 独立词形系列 | 3 current；2 description fixes | active |
| D-C-056 | Spell name review — Teleport 词形系列 | 1 current + 2 axed；1 rename + 1 description retranslation | active |
| D-C-057 | Spell name review — Control 词形系列 | 3 axed；2 new + 1 reused；1 rename | active |
| D-C-058 | Spell name review — Fire Storm 词形系列 | 1 current + 1 axed；1 description wording fix | active |
| D-C-059 | Spell name review — Haste 词形系列 | 2 current + 1 axed；no text fixes | active |
| D-C-060 | Spell name review — Invisibility 词形系列 | 2 current；1 rename | active |
| D-C-061 | Spell name review — Abjuration 词形系列 | 1 current + 1 axed；1 wording fix | active |
| D-C-062 | Spell name review — Infusion 词形系列 | 3 axed；no text fixes | active |
| D-C-063 | Spell name review — Song 词形系列 | 2 current + 1 axed；no text fixes | active |
| D-C-064 | Spell name review — Animate 词形系列 | 1 current + 1 axed；1 rename + 1 description fix | active |
| D-C-065 | Spell name review — Shot 词形系列 | 3 current；1 description retranslation | active |
| D-C-066 | Spell name review — Hurl 词形系列 | 3 current；1 rename + shared description fixes | active |
| D-C-067 | Spell name review — Launch 词形系列 | 3 current；2 description fixes | active |
| D-C-068 | Spell name review — Blast 词形系列 | 2 current + 1 axed；1 description retranslation | active |
| D-C-069 | Spell name review — Blade 词形系列 | 1 current + 2 axed；1 description retranslation | active |
| D-C-070 | Spell name review — Destruction 词形系列 | 4 current；1 rename + glossary sync | active |
| D-C-071 | Spell name review — Warp 词形系列 | 2 current + 1 axed；2 description retranslations | active |
| D-C-072 | Spell name review — Might/Other 目标系列 | 5 current；5 description fixes | active |
| D-C-073 | Spell name review — Vortex 词形系列 | 1 current + 1 axed；1 rename + wording fixes | active |
| D-C-074 | Spell name review — Strike 词形系列 | 2 current；no text fixes | active |
| D-C-075 | Spell name review — Sacrifice 词形系列 | 1 current + 1 axed；1 description retranslation | active |
| D-C-076 | Spell name review — Regeneration 词形系列 | 1 current + 1 axed；1 description fix + glossary sync | active |
| D-C-077 | Spell name review — Recall 词形系列 | 1 current + 1 axed；no text fixes | active |
| D-C-078 | Spell name review — Phantom 词形系列 | 2 current；2 description fixes | active |
| D-C-079 | Spell name review — Missiles 词形系列 | 1 current + 1 axed；1 description retranslation | active |
| D-C-080 | Spell name review — Healing 强度系列 | 2 current；2 description fixes | active |
| D-C-081 | Spell name review — Injury 词形系列 | 2 current；1 rename + 1 description retranslation | active |
| D-C-082 | Spell name review — Ensnare 词形系列 | 2 current；1 description retranslation | active |
| D-C-083 | Spell name review — Malign 词形系列 | 2 current；1 description fix | active |
| D-C-084 | Spell name review — 成对词根批次 | 16 current + 7 axed；3 renames + 7 description fixes | active |
| D-C-085 | Spell name review — 独立批次 A1 | 20 current；6 description fixes | active |
| D-C-086 | Spell name review — 独立批次 A2 | 20 current；2 renames + 9 description fixes | active |
| D-C-087 | Spell name review — 独立批次 A3 | 20 current；2 renames + 7 description fixes | active |
| D-C-088 | Spell name review — 独立批次 A4 | 20 current；1 rename + 7 description fixes | active |
| D-C-089 | Spell name review — 独立批次 B1 | 10 current；1 rename + 2 description fixes | active |
| D-C-090 | Spell name review — 独立批次 B2 | 30 current；2 renames + 10 description fixes | active |
| D-C-091 | Spell name review — 独立终批 B3 | 16 active + 2 internal + 2 dummy + 31 axed；1 rename + 13 description fixes | active |
| D-C-092 | Monster full-inventory review | 795 identities；13 display-name + 102 description changes；124 compatibility deferrals | active |
| D-C-093 | Dungeon world display-text review | 789 identities；524 DES slots；localized note snapshots；production-bound evidence | active |
| D-C-094 | montitle review (#24 extension, Issue #71) | 86 identities；80 keep + 6 adjust | active |
| D-C-095 | Upstream 0.35 trunk B0 terminology (#147) | glossary 定稿；资产与 defaults 后续实施 | active |
| D-C-096 | B0-2 missing terms and mutagenic (#147) | 补登记；诱变词根统一，固定法术名例外；资产修订交接 | active |
| D-C-097 | B0-3 glossary table ownership (#147) | core 接收非 catalog 词；叛教铭文保留；字面括号误报交 A3 | active |
| D-C-098 | B0-4 shared catalog keys and registration (#147) | 叛教者／束缚对齐共享键；134项登记、6项 catalog 待修 | active |
| D-C-102 | Ability and mutation semantic names | 资质欠佳／持久衰竭；献祭爱；先祖生涯 | active |
| D-C-103 | Four Hell world-name dependencies | 欣嫩谷／悲叹河／塔尔塔罗斯／迪斯；文学精确例外 | active |
| D-C-104 | Hepliaklqana the Forgotten | 被遗忘者惠普利亚卡纳；长名、正文与祭坛共用被动称谓 | active |
| D-C-105 | Talos artefact proper name | 塔洛斯；塔洛斯之甲，区别 Tartarus | active |
| D-C-106 | draconian shifter | 龙人移位者；空间移位，区别身体变形 | active |
| D-C-101 | Spell school display names | 全称统一为系；法术列表两字简称；闪避说明消歧 | active |
| D-C-100 | GENDER_NEUTRAL singular pronouns | 他 / 他的 / 他自己 / 他；移除 ZH 中性先祖 neuter 映射 | active |
| D-C-129 | Upstream sync bone dragon armour rename | bone scales→bone dragon armour，「骨龙甲」；技能经验调试行 | active |


### D-C-099 — 2026-10-22 trunk 同步中的 Tranquillity 拼写修正

- **Type**: C — Upstream spelling alignment
- **Status**: active
- **Date**: 2026-10-22

- 上游范围：`43d89d912df097cc41fa7509e05999a01c92d1b3` → `32f959a6b094e375b291c6452be3bc58c622a7bf`。
- `art-data.txt` 与 TextDB 的当前英文身份统一为 `amulet of Tranquillity`（双 l），中文仍沿用 D-C-095 的“宁静项链”。
- `amulet of Tranquility` 仅作为旧拼写兼容项保留；不把已更正的上游 lookup key 翻译成中文，也不把本次拼写修正当成另一件神器。
- 其余新界面词与技能、变形名复用当前术语；随机饰品外观中的 `corded` 译为“缠绳”，与 Ashenzari 的装备绑定状态分开。

### D-C-104 — Hepliaklqana the Forgotten 的被动称谓

- **Type**: C — Contextual semantic correction
- **Status**: active
- **Date**: 2026-11-01
- **Choice**: `Hepliaklqana the Forgotten → 被遗忘者惠普利亚卡纳`。神祇长名、主正文与祭坛说明同步；短名惠普利亚卡纳保持。
- **Rationale**: `the Forgotten` 指被遗忘者，原“遗忘者”容易成为遗忘他人的主体。主正文中的愿意铭记祖辈并与最伟大祖辈并肩战斗者是信徒，不能将并肩者误接为神。英文证据为 `dat/database/godname.txt:Hepliaklqana lastname`、`dat/descript/gods.txt:Hepliaklqana`、`dat/descript/features.txt:A hazy altar of Hepliaklqana`。
- **Scope**: 仅此神的明确英文长称及直接回指；不将随机姓名中的同形 `the Forgotten`、记忆主题的一般词或拉丁称号 `Damnatio Memoriae` 一并重命名。后者本轮保留为非必改风格建议。


### D-C-105 — Talos 神器专名与 Tartarus 的区分

- **Type**: C — Proper-name correction
- **Status**: active
- **Date**: 2026-11-01
- **Choice**: `Talos → 塔洛斯`；TAG34 兼容神器 `armour of Talos → 塔洛斯之甲`。
- **Rationale**: 实际英文器名为 Talos，`dat/descript/unrand.txt:armour of Talos` 描述为需要巨大身躯才能穿戴的笨重青铜板甲。旧“塔耳塔洛斯”混入另一专名的词形，不能用作 Talos 的转写。本次完整固定神器名称依赖组已审读；此器正文没有 Talos 的中文回指，保持原有完整器物描述。
- **Scope**: 只纠正该神器的显示名及其 Talos 词根；不更改 `art-data.txt` 的英文身份、TextDB 查找键、枚举或生命周期，不恢复已移除玩法。D-C-103 的地狱领域 `Tartarus → 塔尔塔罗斯` 及其文学例外均不受本项影响。


### D-C-106 — draconian shifter 的空间移位语义

- **Type**: C — Contextual monster-name correction
- **Status**: active
- **Date**: 2026-11-01
- **Choice**: `draconian shifter → 龙人移位者`，取代龙人变形者。
- **Source**: 完整检索 shifter／shapeshifter 依赖，包括 `dat/mons/draconian-shifter.yaml`、`mon-spell.h:MST_DRACONIAN_SHIFTER`、EN/ZH怪物正文、职业Shapeshifter、形态变化怪物与显示后缀，以及 `dat/des/sprint/fedhas.des:oklob plant ... name:shifter` 自定义怪物。
- **Rationale**: 龙人此职业当前法术是 Dimension Anchor、Blink Other、Blink Range、Blink Allies Encircle；操纵战场位置及阻止空间传送，不改变身体形态。其旧正文“任何地方／世界之外”与现行技能不符，已由代码owner同步收窄英文承诺。中文正文明确阻止空间传送，不声称禁止普通走动。
- **Dependency boundary**: 职业 `Shapeshifter → 变形人`、shapeshifter／glowing shapeshifter 与 shape-shifter 提示指真正形体变化，保留各自当前译法。fedhas 自定义 `oklob plant shifter` 会 Blink Other，具有相同的空间含义；其正文是 `<oklob plant annihilator>` 别名，保持英文键与别名，不新增身份或恢复玩法。当前SourceDB没有独立plain shifter词条，不由此发明全局词根替换。
- **Scope**: 只修此龙人怪物的独立显示名与同身份正文，保留英文查询、枚举、生成表和生命周期。采用现有龙人基词，不把shifter混同Shapeshifter职业或变形怪。

### D-C-107 — ambrosia 药水与状态词根统一为神食

- **Type**: C — Effect-root consistency correction
- **Status**: active
- **Date**: 2026-11-03
- **Choice**: `status|Ambros → 神食`；`status|ambrosia-drunk → 神食酣醉`；
  长描述 `You are regenerating under the effects of ambrosia. → 你正在神食的作用下再生。`
  三处与既有 `ambrosia → 神食` 药水名共用神食词根。
- **Rejected**: `status|ambrosia-drunk → 仙酒醉`（与神食药水错开词根的旧保留）, `status|Ambros → 仙酒`（同一状态的第二套词根）
- **Source**: `duration-data.h:611` 的 DUR_AMBROSIA 定义（灯标 `Ambros`、
  短标签 `ambrosia-drunk`、内部名 `ambrosia`、长描述 `You are regenerating
  under the effects of ambrosia.`）；`status.cc:201` 对灯标与短标签使用
  `C_("status", …)`、对长描述使用 `T_(…)`；`item-name.cc:934` 的
  `T_("ambrosia")` 与药水名；`potion.cc:423` 的 PotionAmbrosia（困惑 +
  DUR_AMBROSIA 再生）；`descript/zh/backgrounds.txt` 武僧开局的“神食药水”。
- **Rationale**: 玩家报告“神食药水”与其状态“仙酒”不一致。药水名、
  武僧描述与 glossary items 行一直是神食；状态灯与短标签沿用旧共享键的
  仙酒／仙酒醉，长描述又残留第三种写法“仙酿”（D-C-096 已判定弃用），同一效果在三个显示面各叫
  一名。D-C-096 原本已定“药水词根神食、状态神食酣醉并弃用仙酿／仙酒”，
  D-C-098 为不改既有 catalog 只把短标签退回仙酒醉，属最小改动取舍而非
  语义裁决；该取舍被当成“故意保留”留到现在，用户本次明确要求统一。
  机制核对：DUR_AMBROSIA 期间持续恢复生命与法力并伴随困惑，灯标
  `Ambros` 只指物质本身，短标签 `ambrosia-drunk` 指饮下神食后的沉醉状态；
  “神食”对应物质、“神食酣醉”对应状态；状态灯仍为两字，短标签由
  三字增至四字；顶栏显示依现有截断逻辑处理。状态说明正文（`descript/zh/status.txt` 的 ambros 条）
  用“恢复生命值和法力，但同时也处于混乱状态”陈述机制，不指称物质名，
  无需改词。
- **Scope**: 只统一这一效果的三个显示面及其 glossary 登记、导出与机制
  审阅卡，不改变 DUR_AMBROSIA 的枚举、持续时间、困惑联动、药水注册或
  存档身份。同为药水状态但不共享英文词根者不并入：`moonshine → 私酒`
  对 `vertigo → 眩晕`、`mist → 雾` 对 `insubstantial → 虚体`、
  `lignification → 木质化` 对树形态、`might` 药水名与状态 `强效`
  （D-B-022 的语境拆分）、`brilliance` 药水名“智慧”与状态“聪慧”
  （共用“慧”字，英文 light 亦缩写为 Brill）保持现状。
- **Supersedes / narrows**: 取代 D-C-098 关于 `status|ambrosia-drunk` 的
  单项决定（该行“既有 catalog 保持不变”的范围仅限此键，其余条目继续
  有效），并落实 D-C-096 已声明的仙酿弃用；D-C-096 的历史清单不改写。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`、
  `docs/character-mechanics-review-results.md`。

| Context | ZH | 依据 |
|---|---|---|
| `status\|Ambros` | 神食 | DUR_AMBROSIA 状态灯；与药水名同词根，灯标仍为两字（短标签另由三字增至四字，见 Rationale） |
| `status\|ambrosia-drunk` | 神食酣醉 | DUR_AMBROSIA 短标签；取消药水说明、@ 行与标记 |
| `You are regenerating under the effects of ambrosia.` | 你正在神食的作用下再生。 | DUR_AMBROSIA 长描述；status.cc 以 T_ 平键查找 |


### D-C-108 — 药水状态显示面词根对齐（enlightened / confused）

- **Type**: C — Effect-root consistency correction
- **Status**: active
- **Date**: 2026-11-03
- **Choice**: `You are enlightened. (Will+) → 你处于启迪状态。（意志+）`；
  `status|confused → 混乱`。
- **Rejected**: `status|confused → 困惑`（同一状态的灯标与长描述已用混乱；困惑保留给固定法术名与感受消息）
- **Source**: `duration-data.h:247` 的 DUR_CONF（灯标 `Conf`、短标签
  `confused`、长描述 `You are confused.`）；`duration-data.h:502-506` 的
  DUR_ENLIGHTENED（灯标 `Will+`、短标签 `enlightened`、长描述
  `You are enlightened. (Will+)`、结束消息 `Your enlightenment fades.`）；
  `status.cc:201-203` 对灯标/短标签用 `C_("status", …)`、对长描述用 `T_(…)`；
  DUR_CONF 的生产者 `player.cc:4797` `confuse_player()`（beam.cc、cloud.cc、
  god-wrath.cc、xom.cc、potion.cc 的 ambrosia 均经此入口）。
- **Rationale**: 两个状态各自只差一个显示面就同根，属同一类词根漂移。
  DUR_CONF 的灯标（`status|Conf`）与长描述（`You are confused.`）已是
  “混乱”，glossary 的 `confusion → 混乱`、怪物状态说明与 ambrosia 状态
  说明也统一用“混乱”，只有短标签仍是“困惑”，玩家在 `@` 行、标记与取消
  药水说明会看到与状态灯不同的词。DUR_ENLIGHTENED 的短标签（启迪）、
  结束消息（`你的启迪消退了。`）与药水名“启迪药水”都是“启迪”，
  `docs/glossary.md:584` 也明定效果／状态词根为“启迪”，只有长描述写成
  “顿悟”；`descript/zh/status.txt:711` 的“顿悟”是英文 `epiphany` 的散文
  译法，不是状态名，保留不动。
- **Scope / boundaries**: 只改这两个状态的显示面与 glossary 登记，不改变
  DUR_CONF／DUR_ENLIGHTENED 的枚举、时长、来源或联动。明确不改：固定
  法术／能力标题 `Confusing Touch → 困惑之触`、`Confusion Gaze → 困惑凝视`
  （D-C-081 系列既定），普通 `confusing` 形容词与感受消息（`你感到…困惑`,
  `You feel less confused.`），怪物附魔身份 `ENCH_CONFUSION`，以及
  `confusing by touch → 触之迷惑`（独立状态键）。不做全游戏 confusion
  词根重命名。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `crawl-ref/source/catch2-tests/test_zh_translation.cc`、`docs/glossary.md`、
  `docs/glossary.utf8`、`docs/decisions.md`、
  `docs/character-mechanics-review-results.md`。

| Context | ZH | 依据 |
|---|---|---|
| `status\|confused` | 混乱 | DUR_CONF 短标签；与灯标 Conf、长描述同根 |
| `You are enlightened. (Will+)` | 你处于启迪状态。（意志+） | DUR_ENLIGHTENED 长描述；与短标签、结束消息、药水名同根 |

### D-C-109 — 佐姆重做同步新增术语（张力／祝福／人偶剧团）

- **Type**: C — Upstream content terminology intake
- **Status**: active
- **Date**: 2026-11-05
- **Choice**: `tension → 张力`；`blessing → 祝福`（`blessing of X → X之祝福`）；
  `guardian → 守卫`；`mannequin → 人偶`；`troupe → 剧团`；
  `chaos battleshape → 混沌战斗形态`；`battlecube → 战斗立方`；
  `protean → 千变`；`cleave / cleaving → 顺劈`；`eisegesis → 曲解经文`
  （能力名 `Chaos Eisegesis → 混沌曲解`，与既有 `Divine Exegesis → 神圣释经`
  相对）；`spellstride → 法术阔步`；`sneaky → 诡秘`；`disguise → 伪装`；
  `minibane → 短暂灾祸`；`doppleganger → 二重身`；`floor lock → 封梯`；
  新增药水／卷轴 `potion of berserk sage → 狂暴贤者药水`、
  `potion of expedience → 权宜药水`、`scroll of frog → 青蛙卷轴`、
  `scroll of plinking → 飞石卷轴`；`Xom's Arena → 佐姆竞技场`。
- **Rejected**: `eisegesis → 混沌释经`（保留“释经”给 exegesis 的既有词根，
  曲解经文体现强解经文、退去提示 `divinely inspired misunderstanding`）；
  `guardian → 守护者`（状态灯需短标签，且避免与既有守护者描述混同）；
  `mannequin → 傀儡`（傀儡对应 golem 类构装，人偶保留剧场道具本义）；
  `Arena → 角斗场`（术语表固定 Arena 为竞技场）
- **Source**: 上游 trunk `7f52e8de5c` 的佐姆张力／祝福重做；`xom.cc`、
  `status.cc`、`item-name.cc`、`dat/descript/status.txt`、
  `dat/descript/monsters.txt`、`dat/database/godspeak.txt`。
- **Rationale**: 同批新增概念需一次登记，避免状态灯、物品名、怪名与
  佐姆台词各自漂移；状态灯采用 2–4 字短标签，描述正文可展开。
- **Scope / boundaries**: 只登记本批新增显示词根，不改既有 `Divine Exegesis`
  神圣释经、`Arena` 竞技场、`Cleave status` 顺劈等既有裁决；不重命名
  旧版心情／无聊机制的残留文本（上游已删除对应内容）。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `crawl-ref/source/dat/database/zh/godspeak.txt`、
  `crawl-ref/source/dat/descript/zh/{status,monsters,items,monstatus}.txt`、
  `crawl-ref/source/dat/defaults/messages.txt`、`docs/glossary.md`、
  `docs/glossary.utf8`、`docs/decisions.md`。

### D-C-110 — Hexes 与 curse 词根分离

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-10
- **Choice**: `Hexes → 妖术系`；两字简称 `Hex → 妖术`；
  `hexer → 妖术师`；`Hexslinger → 妖术射手`；`hex mastery → 妖术精通`。
  `hexed → 被支配`（ENCH_HEXED 是支配状态）。
- **Source**: 用户在两模型术语审阅后确认；学派与技能、先祖职业及相关描述。
- **Rationale**: 将妖术学派与真正的 curse 诅咒区分，统一菜单、物品铭文与说明。
- **Scope / boundaries**: 取代 D-C-101 的 Hex 简称及旧 Hexes 词根；
  `curse → 诅咒`、`Maledictor → 诅咒师` 确认不变；
  Maledictions 书名后缀和神器属性 `curses,` 不变。
  随机书名中的 Curses / Malediction 等仍保留诅咒，不按池名整体替换。
- **Affected files**: 中文 source、descript、randbook 资产；glossary 及生成伴随文件；
  test_zh_issue149.cc 的先祖职业预期字符串。

### D-C-111 — 无间门派师父人名与说话者称呼

- **Type**: C — Proper-name terminology intake
- **Status**: active
- **Date**: 2026-11-11
- **Choice**: `Yunchang → 云长`、`Lu Zhishen → 鲁智深`、`Xiang Ba → 项羽`、
  `Ma Yunglu → 马云騄`、`Hu Sanniang → 扈三娘`、
  `Gene Jian Bin → 张三丰`、`Cai Fang → 越女`；
  共同说话者简称 `The Council → 无间门派`，与 `the Wu Jian Council` 长名一致。
- **Source**: 用户在本次神祇漏译修复中最终确认的师父人名；
  上游作者 dillytin 在 [crawl/crawl PR #1953 的评论](https://github.com/crawl/crawl/pull/1953#issuecomment-841180143)
  说明 `Xiang Ba` 是项羽（霸王）之名的改写。
- **Rationale**: `Xiang Ba → 项羽` 对应上游作者确认的原型，不是本土化替换。
  `Gene Jian Bin`、`Cai Fang` 的原型未能确定，用户有意将其中文显示
  分别替换为适合门派语境的张三丰、越女；这两项是本土化替换，不是音译。
  马云騄使用“騄”字，现有默认 Maple Mono NF CN 字体包含 U+9A04 字形，
  不需新增字体或修改图集。
- **Scope / boundaries**: 师父人名仅在 `Wu Jian sifu` 显示上下文翻译，
  英文随机池及其随机数抽取保持原样；共同说话者仅调整 `The Council` 的中文译文。
- **Affected files**: `message.cc`、`religion.cc`、中文 `source.txt`、
  `docs/glossary.md` 及其生成伴随文件。

### D-C-112 — contamination 与 mutagenic radiation 分离

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-11
- **Choice**: `contamination / magic contamination / magical contamination
  → 魔法污染`；`mutagenic radiation → 诱变辐射`。
  HUD 的 `Contam`、紧凑 `Cont ` 以及污染程度／污染伤害等短标签可简称“污染”；
  `status|Contam` 和完整 `Contam:` 标题使用“魔法污染”。
- **Rejected**: 所有 contamination 均译为“诱变辐射”（把污染误译为辐射，
  并将英文两个不同概念混为同一机制名）。
- **Source**: 用户确认；`player.cc` 的污染累积与衰减机制、`output.cc` 的
  Contam 百分比 HUD，以及英文 `dat/descript/{status,spells}.txt`。
- **Rationale**: contamination 是可累积并随时间消退的魔法量，采用“魔法污染”
  能直接对应数值、状态、施法代价与消退过程。当前英文描述资产仅在
  `Contam status` 与 `Yara's Violent Unravelling spell` 中明确使用
  `mutagenic radiation`，这两处保留“诱变辐射”，不反向用它替代机制名。
- **Scope / boundaries**: 统一中文 catalog、状态、物品、法术、云雾、地形、
  神罚和神器描述中的 contamination；替代旧 Contamination 译法及 D-C-096
  中将 mutagenic radiation 复用为机制名的依据。D-C-096 的“诱变”词根及
  诱变光芒、诱变能量、诱变排水口等其他复合词不变；英文明确使用
  magical radiation、irradiate 等的辐射描述不按 contamination 替换。
  英文协议、查找键与法术专名不变。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `crawl-ref/source/dat/descript/zh/{status,items,spells,clouds,features,gods,unrand}.txt`、
  `docs/glossary.md`、`docs/glossary.utf8`、`docs/decisions.md`。


### D-C-113 — 玩家鬼魂括注后缀 ghost

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-12
- **Choice**: `ghost → 鬼魂`，用于 player ghost 括注后缀，以及共用同一 SourceDB 键的 MONS_GHOST 旧版占位怪名。
- **Source**: S25；`directn.cc` 的 `MONS_PLAYER_GHOST` 描述分支及 `mon-util.cc` 的 `zh_monster_name`；既有 `player ghost → 玩家鬼魂`。
- **Rationale**: 与玩家鬼魂全称一致，并与 `MONS_SPECTRAL_THING` 的 `spectre → 幽灵` 后缀区分。
- **Scope / boundaries**: SourceDB 的独立 `ghost` 键用于 player ghost 括注后缀，以及共用同一 SourceDB 键的 MONS_GHOST 旧版占位怪名（`dat/mons/ghost.yaml` → `zh_monster_name` → `T_(en.c_str())`）；`spectre`、其他复合名称及英文协议键不变。
- **Affected files**: 中文 `source.txt`、`docs/glossary.md`、`docs/glossary.utf8`。

### D-C-114 — mutation 机制名词

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-12
- **Source**: 维护者批准统一为变异；POT_MUTATION、notes.cc、describe.cc 与 artefact.cc 显示消费者。

mutation 作为游戏机制名词统一为“变异”，包括变异药水、变异记录与抑制标题。rMut 短标签采用“抗变异”（6 列），完整名称为“变异抗性”。生物学／古生物学引文保留“突变”；动词、调试文本与查询身份不机械替换。mutagenic 及 mutagenic power 继续遵循 D-C-096 的“诱变／诱变力量”。旧存档显示快照不迁移。


### D-C-115 — 第十一轮玩家命名与界面术语裁决

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-13
- **Source**: 维护者明确决定“全部按建议”；第十一轮 brief 及建议积压命名处置表。
- **Evidence**: 本轮基线、当前条目及消费者见 [冻结清单](archive/r11-terminology-2026-11-13/consumers.json)。旧抽样输入保留；清单中的内部身份是核查入口，不因同名字面量而成为翻译目标。

| 决定 | 显示范围与消费者 | 保留与例外 |
|---|---|---|
| jewellery → 首饰 | item-name.cc、invent.cc、item-use.cc、shopping.cc、command/lookup显示；SourceDB分类、商店类别、教程、FAQ及首饰相关状态说明 | jewel/gem宝石、普通装饰物、护符的trinket/bauble不机械替换；数据库宏键及CMD身份保持英文 |
| 普通magic → 魔法；MP资源 → 法力 | beam.cc魔法伤害、mon-info.cc施法能耗描述仍为魔法；item-name.cc的POT_MAGIC词根用potion full name语境；quiver.cc资源参数、melee-attack.cc汲取资源用各自语境 | colour.cc颜色身份和l-crawl.cc Lua返回值不翻译；不全库把magic换成法力；英文输出不变 |
| character dump → 角色报告 | chardump.cc、command.cc、end.cc、files.cc、main.cc显示、FAQ和hints的生成、浏览、结果及载入文件提示 | dump文件名、morgue路径、CMD_CHARACTER_DUMP和协议不改；普通角色信息界面不借此重命名 |
| Heavenly Storm → 天堂风暴 | ability.cc、duration-data.h、status.cc及能力、状态、云说明；结束/重复施放消息同名 | 保留状态计数的现有格式；布局宽度仍需玩家验证；不改无关heavenly叙述 |
| Fugue → 赋格 | duration-data.h、status.cc与结束消息；法术Fugue of the Fallen保持亡灵赋格 | damned与fallen灵魂限定词保留差别；book of decay的nine-day fugue是普通神游，保留，因此reject只约束状态灯及专用结束键 |
| 引文格式保留现状 | quotes.txt及引文面板 | 只修可确认语义；不开展全库引号、署名或缩进改写 |
| deep troll → 深地巨魔 | 三个MONS_DEEP_TROLL系列的完整名称、earth mage/shaman描述，经mon-util.cc/describe.cc读取 | 普通troll仍为巨魔，Abyss仍为深渊；英文怪物身份及查找键不改 |
| Horror → 惊骇；Fear → 恐惧 | DUR_HORROR状态灯、强度短名、status说明、player-reacts.cc开始/升级消息 | _end_horror只清状态，没有结束台词；不凭空新增消息；怪物专名、引文及普通horror叙述不机械改名 |

**AC 界面用法澄清（复审建议）**：HUD与神器属性中的AC沿用“护甲”，变异列表及长说明沿用“防御”；指向同一数值。只登记作用域，不作全库替换。

**Reject 边界**：仅对能由现有工具安全识别的英文词组或语境键登记旧译；不把普通magic的“魔法”、Fear的“恐惧”、Abyss的“深渊”设为全库弃用词。配对英文正文和SourceDB键是判定证据，不能凭中文子串替换内部身份。

**2026-11-13 R20/R21 已确认资源条目核销**：沿用本决定的 MP →“法力”，先修复已确认的十五个 trunk 资源条目：Kryia 的法力药水恢复提示、试剂齐射的 MP 不足提示、低 MP 警告、MP 相关变异的名称及消费/恢复说明、生命施法资源合一说明，以及西芙·穆娜引导恢复消息。`high MP`、`low MP`、`magic link` 的显示名分别为“高法力”“低法力”“法力链接”，两线 glossary 的 high/low mp 行同步资源名。实际消费者为 `potion.cc`、`spl-damage.cc::fire_fusillade`、`player.cc`、`ability.cc` 及 `mutation-data.h`/`mutation.cc`；英文身份、存档及查询键不改。

本回查不扩大命名范围：技能 **Evocations → 魔力释放**、实体及法术专名 **Mana Viper / Summon Mana Viper → 魔力毒蛇 / 召唤魔力毒蛇** 保留；已移除的 **Drain Magic** 正式名称仍按既有暂缓记录处理。物品固有魔法、装备感受、法术威力/伤害、物品充能、施法干扰状态及引文不因包含“魔力”而机械改成 MP。同一段落中的普通魔法与 MP 资源逐处区分；“恶魔力量”的跨词子串也不属于此资源术语。

#### 2026-11-13 MP 与 Drain 作用域回查

R19–R21 的全文检索确认项按消费者处理：MP 的恢复、储量、消耗与 HP/MP 转换使用“法力”；元素地脉、普通魔法能量、魔力释放技能及独立专名保持原作用域。Maxwell 网笼捕捉魔法能量的风味叙述保留，仅恢复资源改为法力；楼梯说明只改 Lua 返回文案，不动判断及内部身份。

旧 `Drain → 汲取` 条目保留并收窄为真正的生命或法力转移。`drain_player`、`monster::drain`、`ENCH_DRAINED` 及生命上限暂时降低属于“衰竭”，状态等级、能力代价、先祖转移、负能量攻击、黑色印记、厄灵与相关说明按此处理；真正的吸血、汲取生命治疗和受苦滋养的 HP/MP 收益不改。武器铭印的既有专名不随正文机制说明重命名。历史裁决保留，本段更正其适用范围；内部键、英文输出和旧存档显示快照不迁移。

### D-C-116 — Vertigo 与 Dazed 的机制命名分离

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-13
- **Source**: 维护者批准 Vertigo / vertiginous →“头晕”；明确施加该状态的 dizzying →“令人头晕的”。
- **Evidence**: [逐项消费者与测试期望](archive/r16-vertigo-2026-11-13/consumers.json)，按本线当前源码重新取证；冻结候选包括改动及保留理由。
- **Choice / scope**: DUR_VERTIGO 的灯标、状态短名、状态正文、Alistair's Intoxication 的施法者副作用和 Throw Klown Pie 的状态列表使用“头晕”。现有起止消息“你感到头晕”“世界停止了旋转”及酒意、天旋地转的自然感受表达保留。
- **Exceptions**: Dazed / DUR_DAZED / ENCH_DAZED 继续用“眩晕”，D-C-096 不变。mesmerism 球体实际调用 daze，burstshroom / dizzying spores 经 mon-act.cc 施加 Dazed；AF_CONFUSE 的 dizzying energies / spores、毒烟烧瓶不是 Vertigo。普通旋转、佐姆与假施法台词不按字面改名。dizzying 的新译只约束明确的 Vertigo 施加语境，不向这些例外扩展。
- **Identity / verification**: 英文状态名、查找键、枚举、存档与脚本身份保持原样；回归通过实际 fill_status_info 核对头晕的灯标、短名、正文和英文 TextDB 身份，并核对 Dazed 及其结束句仍为眩晕。不迁移旧存档快照，不作全库“眩晕”弃用。

### D-C-117 — Torpor snail 的机制命名

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-14
- **Source**: 维护者批准 R23-7-03：torpor snail“休眠蜗牛”改为“迟滞蜗牛”。
- **Evidence**: [本线逐项消费者](archive/torpor-snail-2026-11-14/consumers.json)。`dat/mons/torpor-snail.yaml` 定义该怪物；`mon-aura.cc` 的 MONS_TORPOR_SNAIL 光环对邻近目标施加 ENCH_SLOW / DUR_SLOW，并排除 stasis。名称突出其使周围迟缓的机制，不指自身休眠。
- **Landing**: 本线候选，PR 待合并；两条维护线使用同一作用域。

| 消费者 | 修改或保留及原因 |
|---|---|
| SourceDB `torpor snail` | 唯一独立名称值改为“迟滞蜗牛”；没有独立冠词、复数或其他派生名称键 |
| `mon-util.cc` 的 mons_type_name / zh_monster_name、`mon-info.cc` 的 common_name / pluralised_name / to_string、目标及怪物列表 | 通过共享名称键派生显示，自动使用新名；测试中英单数、冠词、复数、列表以及英文 db_name，不另造派生键 |
| `dat/descript/zh/monsters.txt` 同名正文 | 保留“缓慢的腹足类动物”“拖慢”等准确的普通叙述；正文没有旧专名，不强行插入新名 |
| `dat/descript/zh/quotes.txt` 同名引文 | 保留民谣的普通“蜗牛”，不是该怪物专名；英文查询键不变 |
| database/zh、Lua、vault、枚举、YAML 与图块身份 | 未发现独立中文名称消费者；生成、查询、协议与存档身份继续使用 torpor snail / MONS_TORPOR_SNAIL |
| 普通 torpor、Shadow Torpor、其他蜗牛及历史显示快照 | 作用域外，保留原文；不全局替换“休眠”，不迁移旧存档 |


### D-C-118 — 盐之荒原神名既有两写法一致化

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-14
- **Source**: R44 主持裁决；既有两写法一致化，非新命名。
- **Decision**: Sheza 统一为“谢扎”，沿用 Sheza's Dance“谢扎之舞”的词根；Sargol 统一为“萨格尔”，沿用 halazid warlock 中的既有写法。
- **Consumers**: `dat/descript/zh/monsters.txt` 的 `halazid warlock`（Sheza、Sargol），`dat/descript/zh/branches.txt` 的 `Desolation`（两神），`dat/database/zh/montitle.txt` 的 `Zenata title`（泽娜塔，谢扎的追寻者）。`glossary.md` 的同名头衔同步；`source.txt` 与 glossary 的 `Sheza's Dance` 既有“谢扎之舞”保持。
- **Correction**: 此前 Zenata 头衔决定中的非约束跨域备注已标更正并保留历史原文，本决定取代其暂留两种音译的处理。
- **Boundaries**: 两线完整 `dat/`、Catch2 与工具测试检索未发现其他“西泽／赛格尔”消费者或别义；仅统一上述两位神的中文，不改英文查询键、神名身份、法术名或存档快照。没有为 Sargol 新造译名，也不建立全库字形替换规则。


### D-C-119 — Hellion 的正式中文名称

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-15
- **Source**: 维护者批准 hellion“地狱骑兵”改为“地狱魔”。
- **Scope**: 仅 MONS_HELLION 的名称及其派生、复数、所有格显示。旧译额外引入骑兵意象；现名不改变其人形恶魔、天谴施法者身份。
- **Evidence**: [本线冲突核查与逐项消费者](archive/r51-hellion-2026-11-15/consumers.json)。修改前 dat 中“地狱魔”无命中；smoke demon 的正式名是“烟雾恶魔”，审查评语中的“地狱魔”及历史建议“地狱魔头”不构成正式名称冲突。
- **Change**: SourceDB `hellion` 显示值改为“地狱魔”；通用怪物名称、所有格、复数、召唤／幻象组合及列表由同一名称入口派生，不另造英文键。
- **Keep**: monsters.txt 的 hellion 正文未直称旧专名，保留已有天谴说明。未发现 database/zh、引文、vault/Lua 或测试中的独立中文旧名称消费者。hell knight、hellephant、hell hog、hellwing、普通“地狱”叙述均不改；英文键、MONS_HELLION、生成／查询／存档身份及旧显示快照不迁移。
- **Ledger**: 严格台账只同步生成的当前名称事实；人工理由、历史证据与术语快照不作为新命名裁决改写。历史 keep 的命名意见由本决定取代，不删除原记录。


### D-C-120 — 固定神器引号专名的中文语序

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-15
- **Source**: 维护者批准方案 A：固定神器“类型+引号名”调整为“「名」类型”，与随机神器模板一致。
- **Scope**: 仅归档清单中的现行固定神器名称显示值；保留专名和类型用词，不扩展至一般所有格神器或怪物称号。
- **Consumers**: [逐条前后对照](archive/unrand-name-order-2026-11-15/README.md)与[消费者清单](archive/unrand-name-order-2026-11-15/consumers.json)。`art-data.txt` NAME 经 `get_artefact_name()` / `item_def::name()` 用中文名称显示；`get_unrand_name_en()` 及 unrand 描述标题保持英文查询键。glossary 已登记的同名行与 Wyrmbane 生产路径测试同步。
- **Display**: 名称固有内引号采用 randname 的「」；无外层包装时为「屠龙者」骑枪，#418 的历史包装层显示为「+8 『屠龙者』骑枪」；本轮神器显示改为沿用主体已有的成对专名引号（规范为「」），不再新增外层，显示为 +8 「屠龙者」骑枪。无固有专名引号的神器仍补一层标记；附魔、字母/数量、临时修饰和属性/铭文在标记外。怪物和随机书名的显示规则不随此项改变。未知外观不显示真名；英文不变。现行中文名仍可搜索，不改变对象名存储结构或内部身份。
- **Keep**: 专属消息与说明中的独立专名、自然类型叙述、Margery 的同名屠龙者称号、英文名称和存档身份均保留。历史决定及审查快照保留原文，本决定仅取代现行名称的语序。严格台账只由生成器同步必要字段。

### D-C-121 — 新生成随机神器的中文名称语法

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-16
- **Source**: 维护者批准随机神器中文命名改进；依据生产 `make_item_randart()` 的固定种子对照逐类修复。
- **Scope**: 仅新生成的中文随机神器真名与独立未鉴定外观；不迁移已有 `ARTEFACT_NAME_KEY` / `ARTEFACT_APPEAR_KEY`，不改英文、神器属性、随机书名、先祖、固定神器或 gizmo 命名。
- **Grammar**: 普通随机神器与神赐词库的名词型主题用“之”连接基础类型；自身含所有格或“之”的主题采用固有专名引号，避免重复连接。保留自然职业修饰语、既有引号专名与拉丁音节专名的生成入口和比例。数量模板使用与各名词配套的量词；多层数词/动词定语改为数量主题。独立主动谓语池明确动作主体，避免“喂养的蝎子”等施受不清的组合。神祇敬意主题采用“「神名之敬意」类型”，`Supremacy` 在此名词位置译“崇高”；不借此修改共享神名或普通所有格规则。
- **Consumers**: `dat/database/zh/randname.txt` 的 `weapon`、`armour`、`jewellery` 与 Trog/Okawaru/Xom 神赐入口，经 `getRandNameString()` → `replace_name_parts()` → `make_artefact_name()` → `make_item_randart()` 保存生成名。新增 `_randart_*` 语法池仅由这些入口使用；原 `_number_or_qualifier_` / `_thing_names_` / `_verbing_` / `_place_name_` 等共享池保留，随机书名与 Ashenzari 独立入口不迁移。`rand_wpn.txt` 的 Lifebane 改“生命克星”，Extenuating Circumstances 改“情有可原”；其余法律、经济、食品与生造名的刻意戏谑保留。
- **Appearance**: `ring appearance` / `amulet appearance` 经首饰专用 `randart jewellery appearance` 语境直接连接材质和戒指/护符；首饰修饰词自带“的”，消除空格与材质后多余的“的”。武器/护甲保留 `artefact appearance` 原框架；`masterwork` 用“大师级”、`runed` 用“刻满符文”。外观不与属性绑定，不显示隐藏真名。
- **Branches**: 补全 `@branch_name@` 使用的长名查找（三个新键，Arena 复用已有 `The Arena` 的大小写规范键）：the Dwarven Hall → 矮人大厅、the Hall of Blades → 刀锋殿堂、the Enchanted Forest → 附魔森林、the Arena → 竞技场；前三者沿用现有楼梯/分支短名译文，Arena 沿用 glossary。the Pit 在随机神器专用地点池译“深坑”，与 Abyss“深渊”区分；原书名共享地点池不改。
- **Storage/display**: 新名称固有引号属于名称本身；本轮神器显示层沿用固有成对专名引号并规范为「」，无固有专名引号时才补一层标记，附魔与修饰/属性在外；此前转为『』再外包「」的显示做法由此替代（历史记录见 D-C-120）。随机书名与怪物规则保持原样。不在生成层调用显示装饰函数；存储、原名搜索与查询仍遵守既有边界。英文词库同源的缺空行问题仅记录，保持英文数据与随机推进不变。
- **Verification**: 生产路径回归覆盖独立外观、固有引号、长角色名、分支名、数量主题、旧名称保留及中英路径；固定种子前后对照同时记录属性和生成后的 RNG 状态。模板权重与逐项前后对照随候选交付，中文新增语法抽取允许改变中文抽样，非中文路径保持原有抽取。

- **2026-11-16 复审更正（B1）**: `@branch_name@之` 的实际代入也必须遵守上述连接规则：盐之荒原、百兽之巢、史莱姆之坑自身带“之”，使用固有「分支名」主题直接接类型，避免“之……之”；独立分支名称和查询键保持原样。新增三个分支的生产路径回归，并重新检查所有随机名称池的 `@…@之` 边界。
- **同种子外观与 RNG 边界（复审 B4 更正）**: 中文词库的递归抽取可与英文不同，因此同种子中英外观或配色可能不同。只有经 `items()`（`makeitem.cc`）创建时，这些额外抽取才限于该函数建立的物品子生成器，不额外推进其外层 RNG；`acquirement_create_item()`（包括获取、神赐、巫师路径）及 `decks.cc` 等在其外直接调用 `make_item_randart()` 时，则会推进调用当时活动的 RNG，可能影响后续抽取。这类中英差异此前已存在，本次不改随机生成代码；本次调用的神器属性仍在名称生成步骤之前确定。


- **2026-11-17 四项短写补记（维护者批准）**: 中文随机神器专用池将 `展翅飞翔 → 飞翔`、`永无止境的 → 无尽的`、`一百万 → 百万`；职业称谓采用 `理发师兼外科医生 → 外科理发师`。保留“的”、数量、量词、笑话与完整神名，不改其他长名或属性缩写。
- **职业池作用域**: 原 `rand_arm.txt` 的 `_profession_name_` 同时供随机书名使用，故原条目及书名消费者保持原样。在 `randname.txt` 新增第九个中文专用池 `_randart_profession_name_`：按原顺序逐项复制原职业池的 50 个候选及权重，仅改上述职业称谓；只切换 `armour` 的两处引用及其递归神器消费者。原有英文键/词库不动，新中文私有键是为满足维护者“书名不变”的要求，由主 agent 批准的有界实施例外，既有精确池指标/门禁相应扩展。`rand_all.txt` 的 `_number_or_qualifier_` 仍供书名使用，其中旧措辞保留。
- **概率与 RNG 边界**: 候选顺序、权重和每次池查找的抽取次数不变；但中文短写可以跨过既有 25 列名称重试阈值，例如 `深深令人不安的理发师兼外科医生` 为 30 列，短写为 `深深令人不安的外科理发师` 后为 24 列，会改变该组合的重试分支。主 agent 按既有 B4 边界接受这一内在差异，不新增兼容算法。每线固定种子 1380 件对照只出现四个预期名称修改，属性、后续 RNG 状态及英文完整输出一致；这不是对所有中文组合 RNG 一致的保证。沿用 B4：`items()` 内差异留在物品子生成器，外部直接 `make_item_randart()` 则推进当前活动 RNG。只影响新生成名，不迁移旧存档，不改引号、存储和查询隔离。

### D-C-122 — 怪物信息特殊名称引号暂不扩展（D-1）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-1：`mon-info.cc` 的「」特殊名称标记本轮维持现状。
- **Scope**: 不修改 `mon-info.cc` 或其他 C++ 显示代码，不扩大独特/特殊怪物名称的「」覆盖面；现行规则与 #418/#422 等既有实现保持原样。
- **Keep**: 存储、查询与英文身份边界不变；后续若扩展须另行决定并补实际显示消费者与回归。

### D-C-123 — 抗性免疫限定 rFire∞ / rCold∞ / rElec∞ 的正文写法（D-2）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-2。
- **Rule**: 中文正文中“没有 rX∞ 的敌人”统一写作“没有火抗∞/冰抗∞/电抗∞的敌人”；∞ 为数学无穷大 U+221E，不用 emoji，前后不留空格。
- **Change**: `descript/zh/mutations.txt` 的 spark swarm mutation（火抗∞、电抗∞）；SourceDB 三条神器/变异说明（冰抗∞×2、火抗∞×1）。
- **Keep**: 英文键与面板短标签、`spell resistance|rF` 等法术详情全称（D-C-101）不在本项改动范围。独立显示键 `rPois∞` 译作“毒免∞”，包括神器铭文（`art-data.txt` INSCRIP）与属性标题（DESCRIP）；毒素神器说明的完整句（“拥有rPois+/rPois∞的敌人”）保留字面 `rPois∞`，本项不改。

### D-C-124 — 变异旧裸键与 flail 武器名对齐（D-3）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-3。
- **Mutations**: SourceDB 无语境旧键 `acidic bite`、`molten scales`、`repulsion field`、`shaggy fur`、`sharp scales`、`thin skeletal structure`、`tough skin` 对齐 `mutation|...` 与 glossary：酸性撕咬、熔融鳞片、排斥力场、浓密皮毛、锐利鳞片、纤细骨骼、硬化表皮。同一变异的说明消费者同步：熔融鳞片三级说明、排斥力场三级说明、`Your shaggy fur recedes somewhat.`。
- **Keep (mutations)**: `razor-sharp scales` 说明保留“锋利鳞片”（英文 razor-sharp 的直译形容）；`thin skeletal structure` / `tough skin` 各级正文为自然描述句，保留现有“骨骼结构……纤细”“坚韧的皮肤”。获得／扩展／消退 molten scales 的自然叙述（如“熔岩般的鳞片完全覆盖了你的身体”“你熔岩般的鳞片有所消退”）按自然描述保留，不改为变异名。
- **Flail**: `flail` → 链枷（SourceDB 武器名、`dire flail` 物品说明、Edmund 怪物说明），与 `dire flail` 双头链枷同根。`quotes.txt` 文学引文中的“连枷”保留。因英文引文同样含 flail，现有 reject= 扫描无法按文件区分作用域，本项不设 reject= 标记，作用域以 glossary 说明为准。

### D-C-125 — 随机书名中文模板“的”去重规则（D-4）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-4；仅修改 `dat/database/zh/randbook.txt`，不改 `randbook.cc`。
- **Cause**: `_book_owner_prefix()` 生成“%s的”，其后又叠加带“的”的学派形容词池与等级书模板，常见“X的Y的Z的书”。
- **Rule**:
  1. 11 个 `<School> adj` 池（Air/Conjuration/Earth/Fire/Hexes/Ice/Necromancy/Alchemy/Summoning/Translocation/forgecraft）改为不带“的”的 2–4 字定语词干，直接与学派名词拼接（如“炽燃火焰”“凌空雷”）。
  2. 等级书模板中位于主题之后、与拥有者“的”叠加的“的”改为直连、“之”或惯用书名语（如“@_the_subject_@终极@book_noun@”“@_subject_@之乐”“@_the_powerful_caster_@之@_last_or_lost_@@book_noun@”）。`_last_or_lost_`、`_occult_adjective_` 改为不带“的”的词干。
  3. 为消除死灵学派（`@_Evil_adjective_@@_Evil_noun_@` 权重 200）叠加，`_Evil_adjective_` 同样改为词干；两条含“的”的死灵名词改为“洞开坟墓”“失窃灵魂”，`_powerful_caster_` 的“最伟大的木乃伊”改为“至伟木乃伊”。
  4. `_book_adjective_` 保留原有“的”，仅用于独立 `book appearance` 外观显示。
- **Keep**: `%%%%`、`w:N` 权重、条目数量与全部 `@...@` 占位符不变；英文词库、生成算法、RNG 与旧存档书名不迁移。专有短语“幽灵般的远距作用”保留。
- **Verification**: 以与 `_gen_randbook_name()` 等价的离线拼装（同一种子、5000 例，含拥有者与四档难度）比较：改前含 ≥2 个“的”约 53%（≥3 个约 9%），改后 ≥2 个为 0.04%（2/5000，仅来自上述专有短语）。

### D-C-126 — Contamination 残留复核（D-5）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-5 复核。
- **Result**: trunk 中文资产“诱变辐射”仅余 `descript/zh/spells.txt`（Yara's Violent Unravelling）与 `descript/zh/status.txt`（Contam 状态说明）两处，英文均字面写出 mutagenic radiation，按 D-C-112 保留；无遗漏，无改动。

### D-C-127 — quiver 动作／槽位统一为“快捷动作”（D-6）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-6。
- **Scope**: 仅 CMD_QUIVER_ITEM 相关动作／槽位语境：`descript/zh/commands.txt`（自动战斗说明、Android 菜单与摘要、循环/选择命令）、`descript/zh/tutorial.txt`（命令列表与 tutorial4 spellquivering）、SourceDB `(q)uiver`、自动战斗帮助“触发快捷动作”、命令帮助弹药行（含 `<console>` 变体）CMD_QUIVER_ITEM 的“装填”→“设为快捷动作”及“没有可设为快捷动作的常规动作”。
- **Removal**: 删除 SourceDB 已失效的旧自动战斗帮助键（`attack nearest monster` 版本）；`command.cc` 现用 `attack a suitable target` 键，其他含 quiver 的键均有现行消费者。
- **Keep**: 物理颤抖（颤抖/战栗/震颤）、怪物 `quivering %s` → 备有%s、`quotes.txt` 字面箭袋不改。因英文 quiver 同时用于上述保留语境，不设 reject= 扫描。

### D-C-128 — cleave / Fire+ / Vehumet powers 对齐（D-7）

- **Type**: C — Terminology clarification
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 维护者批准 D-7。
- **Cleave**: SourceDB `; cleaves`、`cleave`、`status|Cleave` → 顺劈，`status|cleaving` → 顺劈中；`describe.cc` 怪物攻击表标记 `(Cleave)` → （顺劈）；unrand 键 `reach-cleave` / `reach-cleave, Poleaxe` → 远距顺劈（表示同时攻击触及范围内所有敌人的顺劈机制标签，非自然动词）：完整键 `reach-cleave, Poleaxe` 来自 `art-data.txt` 该条目的 INSCRIP，经 `describe.cc` 的 `T_(entry->inscrip)` 显示为“远距顺劈，长柄斧”；单独键 `reach-cleave` 由同一条目的 `DBRAND: Reach-Cleave:` 经 `_format_dbrand()` 拆出属性标题，再经 `describe.cc` 的 `T_(brand[0])` 与 `database.cc` 的小写化查找显示为“远距顺劈”；Call Canine Familiar 说明“顺劈相邻敌人”，与 D-C-109 词根一致。`electrical cleaving` 保留“电流横扫”（D-C-098）；其他自然动作叙述（如“劈砍”）不在本项范围。
- **Fire+**: `Fire+` / `Fire++` 及 `status|Fire+` / `status|Fire++` → 着火+ / 着火++，与 status `Fire` 着火同根。
- **Vehumet**: `Vehumet powers` 第三句改为“增加这些破坏性法术的射程”，与前句及 SourceDB 能力说明一致。

### D-C-129 — 上游 9cbd9afba78 同步：bone dragon armour 更名与技能经验调试行

- **Type**: C — Upstream rename alignment
- **Status**: active
- **Date**: 2026-11-19
- **Source**: 上游 `ecd2bd72d73..9cbd9afba78`，其中 `e8f38cbe0d` 将 unrand `bone scales` 更名为
  `bone dragon armour`（`art-data.txt` 的 `ENUM` 由 `BONE_SCALES` 改为 `BONE_DRAGON_ARMOUR`，
  `OBJ` 仍为 `OBJ_ARMOUR/ARM_PEARL_DRAGON_ARMOUR`，+6/负担 +7/`SPARM_DEATH`/`SLAY +3`/`SH +6`
  等机制字段不变）；`d49963632c` 等技能系统重构以 `skill_exp_spent` 取代 `you.total_experience`，
  巫师 `=` 命令调试行由 `Total experience` 改为 `Skill experience spent`。
- **Rule**:
  1. 显示名统一为 `bone dragon armour` →「骨龙甲」；`dat/descript/zh/unrand.txt` 条目键、
     `dat/i18n/zh/source.txt` 名称键及 `glossary.md` items 行同步更名。
  2. 长说明「半缝半拆的骨龙躯干…不死之力」内容不变；「骨龙」实体词沿用现有
     `bone dragon → 骨龙`，不用底层 pearl dragon 身份改写显示。
  3. 巫师调试行改为「技能费用等级：%d  已消耗技能经验：%d  下一费用等级所需经验：%d  技能费用：%d」，
     与 `you.skill_exp_spent` 语义一致；其他技能界面文案不改。
- **Keep**: 旧译名「骨鳞甲」只保留在历史账本/冻结证据与旧存档显示快照中，不迁移；
  其他 `dragon scales`（龙鳞甲）系列、`pearl dragon scales` 与 `ghost crab claws` 等条目不改；
  内部枚举、Tile 键与英文身份不翻译。
- **Supersedes / narrows**: 取代 D-C-095 中 `bone scales` 单行的译名与键名；D-C-095 其余条目继续有效。
- **Verification**: 术语上下文 digest `0713804be4c1a7bec95948e56dc70971279386bb2baeef343625455205509769`；
  `verify_zh.sh --profile ci`、物品/世界审核台账再生成与独立代码/译文审核见同步 PR。

### D-C-130 — 上游 b9a05d6564 同步：佐姆人偶剧团计数与封梯救援消息

- **Type**: C — Upstream content intake
- **Status**: active
- **Date**: 2026-11-20
- **Source**: 上游 `9cbd9afba78..b9a05d6564`（Xom 人偶剧团、封梯与救援重做）。
- **Choice**:
  1. 状态灯 `Troupe+`（`status.cc` `_describe_xom_blessing`，待赐予人偶数 > 1 时）→「剧团+」，
     与 `Troupe`「剧团」同根，沿用 `Cleave+`/`Reach+` 加号写法；旁侧 `(+N)` 计数含义由
     `Troupe+ status` 描述正文说明。
  2. `Troupe status` / `Troupe+ status`（`dat/descript/status.txt`）→
     「当有形体的敌人被斩杀时，一旦战斗结束，佐姆就会按它们的模样赐予你人偶。」
     及补充「（此状态旁的数字表示当前有多少个人偶正等待赐予。）」；英文删去 `yourself`
     是上游让宠物击杀也计入人偶，中文相应删去「亲手」。
  3. `Xom raises dopplegangers of enemies you slay.` →「佐姆会为你斩杀的敌人唤起二重身。」
     同步上游删去 `yourself`，术语 `doppleganger → 二重身` 不变（D-C-109）。
  4. 新建 `dat/database/zh/godspeak.txt` 条目 `Xom floor lock rescue` 三条随机台词；
     `Xom sneaky congratulations` 补入上游新增第 2 条台词。术语沿用 `floor lock → 封梯`、
     `troupe → 剧团`、`mannequin → 人偶`（D-C-109）。
- **Keep**: `Indomitable`/`Exegesis`/`mannequin timer`/`battleshape cooldown`/`protean cooldown`/
  `Xom fake banish` 等 `duration-data.h` 新增字段是巫师模式状态名与内部计时器键，不作显示翻译；
  `DUR_XOM_FAKE_BANISH` 无结束消息，内部枚举与存档身份不变；`most pitiful` 期盼魔领主描述属性
  既有路径不改。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `crawl-ref/source/dat/database/zh/godspeak.txt`、`crawl-ref/source/dat/descript/zh/status.txt`、
  `docs/glossary.md`、`docs/glossary.utf8`。

### D-C-131 — 佐姆专属搞怪消耗品谐音译名定稿（狂博／经便／闪砾／雨蛙）

- **Type**: C — Terminology revision (maintainer-approved pun localization)
- **Status**: active
- **Date**: 2026-11-28
- **Source**: 维护者确认将佐姆（Xom）重做新增的 4 种专属搞怪消耗品（`xom.cc` `_xom_joke_consumable`）改译为保留英文原版谐音梗的中文译名，呼应其各自恶搞的经典消耗品原型。
- **Choice**:
  1. `berserk sage`（`item-name.cc` `POT_BERSERK_SAGE`）→「狂博」（完整名「狂博药水」），谐音原型 `berserk rage`「狂暴药水」并兼顾博学／贤哲之义。
  2. `expedience`（`item-name.cc` `POT_EXPEDIENCE`）→「经便」（完整名「经便药水」），谐音原型 `experience`「经验药水」并兼顾权宜／便宜之义。
  3. `plinking`（`item-name.cc` `SCR_PLINKING`）→「闪砾」（完整名「闪砾卷轴」），与原型 `blinking`「闪烁卷轴」首字相同且「砾／烁」形近，同时契合投掷石子砂砾的效果；状态灯 `status|Plink` 与短状态 `status|plinking`（`duration-data.h` `DUR_PLINKING`）同步定稿为「闪砾」，`Plink status` 描述（`dat/descript/zh/status.txt`）相应由「投掷飞石」改为「投掷砂砾」。
  4. `scroll type|frog`（`item-name.cc` `SCR_FROG`）→「雨蛙」（完整名「雨蛙卷轴」），双字谐音原型 `fog`「云雾卷轴」且呼应气象意象与两栖动物本义。
- **Supersedes / narrows**: 取代 D-C-109 中上述 4 种消耗品及 `DUR_PLINKING` 状态译名；D-C-109 其余条目继续有效。
- **Keep**: 通用键 `frog → 蛙`、`miscast.txt` 失误风味句中的「飞石」与 `rand_wpn.txt` 武器名片段「权宜之计」均与佐姆搞怪消耗品无关，保持不变；4 种消耗品正文（`dat/descript/zh/items.txt`）及 `You are rapidly tossing pebbles at your foes.` 正文不提及旧名，保持不变。
- **Affected files**: `crawl-ref/source/dat/i18n/zh/source.txt`、
  `crawl-ref/source/dat/descript/zh/status.txt`、`docs/glossary.md`、`docs/glossary.utf8`、
  `docs/decisions.md`、`docs/character-mechanics-review-results.md`。

### D-C-132 — trunk 专名可理解性 B1 高危项

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-11
- **P0-03**：围巾附魔完整名、紧凑名和神器属性统一使用“双向增伤”，表示伤害输出和承伤都会增加。SourceDB 的 `harm`／`Harm` 共用键用于这一效果。
- **P0-05**：`Jinxbite` 为“厄灵之咬”，状态灯为“厄灵”，短状态为“厄灵环绕”。沿用详情说明的厄灵。与 Doom 机制的“厄运”区分。
- **P0-06**：`Ruin` 状态灯为“破灭”，对应短状态、法术、神技、怪物标签与提示统一用“破灭印记”，修订 D-C-011 的旧名及其后续译法。马科列布的 `Destr` 遵循 D-C-070，显示“毁灭”与原有进度符号。
- **P0-07**：怪物 `silencing` 为“沉默场”，长标签为“散发沉默场”。辛造成的永久 `mute` 为“失声”。
- **P0-09**：怪物 `unsilenced` 为“免疫沉默”，长标签“不受沉默影响”中的机制是施法无需发声。
- **P0-10**：`ophan` 为“座天使”，与天使、智天使、炽天使同系。怪物施法消息通过动态施法者槽获取显示名。
- **P0-11**：`Ostracise` 为“隔绝神恩”，状态灯为“神恩隔绝”，四列顶栏使用“失佑”。神恩暂时受阻并随获得经验恢复。
- **P0-12**：`meek` 为“软弱”，用于降低攻击命中与伤害的普通变异。入的永久献祭 `cowardly` 沿用“懦弱”。

### D-C-133 — 专名可理解性 B2-a 法术与世界状态

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-11
- **Scope**: 同时适用于 `chn-trunk` 与 `chn-0.35-base`，涵盖 10 项法术和 6 项世界、云雾及玩家状态。下表更新现行显示，历史审阅结论仍对应各自冻结的版本。

| 项目 | 裁决与适用范围 |
|---|---|
| P1-S01 | Sap Magic 为“法术阻滞”，状态灯为“阻滞”，玩家短状态与怪物标签为“施法受阻”。受影响的玩家施法后会暂时失去施法能力，怪物施放巫师法术后获得 `ENCH_ANTIMAGIC`，后续受反魔法影响的法术有概率失败。与 D-C-115 的法力资源及 Diminish Spells 的“削弱法术”分开。 |
| P1-S02 | Stunning Burst 为“麻痹电爆”。发射文案写“一股电流”，命中文案使用法术专名“麻痹电爆”。命中后，玩家有电抗时还须通过一次概率判定，怪物的电抗可阻止麻痹。实际施加麻痹时才显示麻痹状态通知。 |
| P1-S03 | Shock 在法术语境中为“电击术”。法术标题及先祖元素师升级使用 `spell title\|Shock`，气元素使说明使用同一法术名。风暴女王之盾的属性标题使用裸键 `Shock`，与神器短铭同为“电击”。其他电击、放电来源与武器品牌使用各自的键。 |
| P1-S04 | Mindburst 为“心智爆裂”，魔杖为“心智爆裂魔杖”。保留无视护甲、受意志力抵抗、对无心智生物无效的机制。 |
| P1-S05 | Gloom 为“阴霾”，与法术正文、怪物被阴霾笼罩的消息及云雾显示同根。失明状态沿用其自身的名称。 |
| P1-S06 | Hellfire Court 为“地狱火宫廷”，召来火焰与天谴恶魔的阿斯摩蒂斯权杖效果使用同名。 |
| P1-S07 | Vex 为“烦乱”，怪物短标为“烦乱”，长标为“狂躁乱击”。保留随机攻击相邻位置及可能打中友方的说明。 |
| P1-S08 | Pyrrhic Recollection 为“燃忆追思”，怪物标签为“燃忆”和“燃忆施法”。无名氏点燃记忆的消息继续显示实际学会的法术，普通燃烧状态沿用原名。 |
| P1-S09 | Ignition 为“燃爆”，在敌人身上引爆火球。爆炸消息仍可称火球，玩家及其盟友继续免受伤害。 |
| P1-S10 | Fulsome Fusillade 为“试剂倾射”，状态灯为“倾射”。施放、法力不足和结束消息使用同一词根。D-C-095 的 Salvo 仍为“齐射”。 |
| P1-W01 | revving 为“暖机中”，revved 为“暖机完毕”。与暖机状态灯、说明及暖机护卫统一。hasted 仍为“加速中”。 |
| P1-W02 | 伊格尼斯神罚的 fire susceptible 为“无法抗火”，fire vulnerable 仍为“火焰易伤”。紧凑栏分别显示 rF0 和 rF-。 |
| P1-W03 | 幽闭恐惧状态灯为“幽闭(-%d)”，帮助标题为“幽闭”。数值随惩罚保留，Fear 仍为“恐惧”。 |
| P1-W04 | enshackling 为“镣铐领域”，状态灯仍为“镣铐”，被控的 Constr 仍为“束缚”。 |
| P1-W05 | flagged portal 为“挂旗传送门”，地形检查采用同名，内容继续说明堡垒和落旗倒计时。 |
| P1-W06 | CLOUD_ELECTRICITY 为“电火花”，说明其轨迹无害。云雾与其他火花各自使用对应的显示键，Lua 的 `dgn.cloud_at` 和 TextDB 查找使用英文名称 `sparks`。 |

法术帮助支持按当前语言的法术名检索，选中条目使用规范英文 TextDB 键，列表及详情使用当前语言标题。

### D-C-134 — 专名可理解性 B2b 神祇、称号与主动能力

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-11
- **Scope**: 同时适用于 `chn-trunk` 与 `chn-0.35-base`，涵盖 P1-G01 至 P1-G16。下表以 trunk 基线 `45f1603170` 的生产身份核定，历史审阅结论仍对应原冻结版本。

| 项目 | 裁决与机制依据 |
|---|---|
| P1-G01 | **延缓时间**（Bend Time）尝试减缓相邻的非固定怪物，暂时麻痹或石化的怪物仍可被减速，判定取决于怪物生命骰及以祈神技能计算的威力。**时间扭曲**（Temporal Distortion）使玩家短暂缺席，让怪物、云雾等继续行动数回合。两能力各用自己的显示名（`god-abil.cc` 的 `cheibriados_time_bend`、`cheibriados_temporal_distortion`）。 |
| P1-G02 | **活力祝福**（Vitalisation）暂时提高并维持力量、智力、敏捷，提供对中毒、常规混乱、石化、疾病和瘴气附加效果的保护。神食药水等强制混乱和瘴气云的直接伤害仍会生效；能力不恢复生命或法力。状态灯简为“活力”，短状态、施加、保护和结束消息使用“活力祝福”，瘴气保护提示明确挡住的是附加效果（`god-abil.cc` 的 `zin_vitalisation`、`zin_remove_divine_stamina`，`player.cc`、`cloud.cc`）。 |
| P1-G03 | **疾速战技**（Finesse）将常规武器和徒手攻击的间隔减半，伐木工之斧等固定攻速武器除外。计算时抵消加速对攻击间隔的贡献，狂暴会结束它。首次发动提示为“你现在可以施展快如闪电的攻击。”状态灯为“神速”，短状态为“攻击神速”。Heroism 的能力菜单用“英勇气概”，Fast 为“加速”，Swift 为“迅捷”（`player-act.cc` 的攻击延迟和狂暴处理、`duration-data.h`）。 |
| P1-G04 | **怠慢惩戒**（Slouch）伤害视野内移动比玩家快的有效怪物，按移动速度差计伤。伤害范围使用 `LOS_NO_TRANS`，隔着透明墙可见的怪物不会受伤。排除固定不动、麻痹、被辛震慑或完全石化的怪物、投射物及未混乱的沉睡怪物。辛的震慑（`ENCH_DUMB`）也计入 `paralysed()`，因而满足 `helpless()`；移速达标的眩晕怪物仍会受伤。对可能受伤的友方仍触发攻击确认（`god-abil.cc` 的 `is_slouchable`、`slouch_damage`、`cheibriados_slouch`，`spl-util.cc` 的 `apply_area_visible`，`monster.cc` 的 `paralysed` 与 `helpless`）。 |
| P1-G05 | **跳脱时间**（Step From Time）使玩家暂时离开时间流，玩家自身不经历这段时间，地牢与怪物照常行动。附近部分清醒的非固定敌人会被移出视线。清醒、非固定且原本可以入睡的敌人有概率再入睡，概率随祈神提高；玩家返回时先于 `LOS_NO_TRANS` 范围内的怪物行动，隔着透明墙可见的怪物除外（`god-abil.cc` 的 `cheibriados_time_step`，`monster.cc` 与 `actor.cc` 的入睡判定）。 |
| P1-G06 | **元素大军**（Elemental Force）仅处理附近由玩家产生、且类型适用的云雾。成功生成短暂的友方元素生物后才移除对应的云雾；祈神技能影响一次召唤数量的上限（`god-abil.cc` 的 `find_elemental_targets`、`qazlal_elemental_force`）。 |
| P1-G07 | **抽牌堆**（Draw Stack）消费已排定顺序的牌堆的下一张牌，常规 deck 仍叫“牌组”。菜单、能力详情、牌堆概览及神祇说明使用同一组术语；没有牌堆属性时，详情按空牌堆只读显示（`decks.cc` 的 `deck_display_name`、`deck_draw`、`stack_contents`，`ability.cc` 的 `_nemelex_desc`）。 |
| P1-G08 | **献祭灵巧**（Sacrifice Nimbleness）废除闪避技能，敏捷属性不变；不能训练护甲时，献祭价值更高。**献祭器物**（Sacrifice Artifice）废除魔力释放技能和依赖它的魔法器物激发，保留延伸攻击武器、变形护符、通天塔雕像，并减弱法杖近战效果。消耗列去掉统一的“献祭”前缀后为“灵巧”和“器物”（`sacrifice-data.h`、`ability.cc` 的 `make_cost_description`）。 |
| P1-G09 | **激发潜能**（Draw Out Power）按虔诚恢复生命和法力，挣脱捕网、蛛网和缠绕，解除混乱、减速、正在石化及恐惧／迷惑，施加力竭和衰竭代价（`god-abil.cc` 的 `ru_draw_out_power`，`ability.cc` 的使用条件及费用）。 |
| P1-G10 | **移形换位**（Transference）迫使指定的生物穿越记忆领域并与先祖换位，玩家可指定自己；取得相应恩赐后，衰竭判定发生在先祖抵达处的相邻位置，排除无法危害的对象及 `is_firewood()` 对象。**理想重塑**（Idealise）治疗先祖并暂时提高防御、近战伤害和施法能力，治疗量及持续时间随祈神提高（`god-abil.cc` 的 `hepliaklqana_transference`、`hepliaklqana_idealise`，`monster.cc`、`melee-attack.cc` 的 `ENCH_IDEALISED` 加成）。 |
| P1-G11 | **黏液化**（Slimify）先把黏液裹在武器或双拳上，下一次合格的直接近战命中时消耗状态，以尝试转化代替伤害。劈砍波及的目标不会触发。目标须为有实体的自然生物或亡灵，排除黏液生物与触手及其节段；地形必须能容纳转化后的生物，转化后原本友好的怪物仍然友好。武器状态和击败笔记用“黏液化”，玩家自身渐进转化的状态用“黏液化中”，紧凑栏分别用“黏液”和“液化”。Oozemancy 保留“软泥术”，遵循 D-A-029（`melee-attack.cc`、`mon-poly.cc`）。 |
| P1-G12 | **灵蛇疾闪**（Serpent's Lash）使接下来的两次普通移动不耗时，蹬墙跳耗两次用量，剩一次时只省一半耗时。疾闪触发的武术攻击伤害提高且无法被闪避，盾牌仍可格挡。状态灯“疾闪(%u)”、帮助标题“疾闪”，紧凑栏用“闪%u”保留次数（`god-passive.cc` 的 `wu_jian_trigger_serpents_lash`、`god-abil.cc`、`melee-attack.cc`）。 |
| P1-G13 | **喧嚣袭敌**（Cacophony）使骚灵附身的护甲自主攻击、可能施加眩晕、衰竭或混乱，玩家不分担护甲伤害且可向护甲所在位置穿射。状态灯、短状态为“喧嚣”；发动与状态消息描述护甲发出声响，再次发动时提示护甲仍在喧闹。状态正文写明附近有敌人时护甲才发动攻击。护甲耗尽、状态届满或离开区域都会结束效果。**燃魂**（Enkindle）使符合条件的伤害法术免法力与施法负重惩罚，提高成功率、威力并强化法术爪。每次成功施放符合条件的法术消耗一份记忆，记忆耗尽或持续期届满时结束并清除剩余记忆。状态灯为“燃魂(%d)”，紧凑栏为“魂%d”，短状态为“燃魂”；与 D-C-133 的“燃忆追思”及普通燃烧各用自己的译名（`ability.cc`、`player-reacts.cc`、`spl-cast.cc`、`spl-util.cc`、`timed-effects.cc`）。 |
| P1-G14 | **屠戮化身**（Vessel of Slaughter）是狂热者印记所授能力，发动时变为“屠戮形态”，触发天谴爆炸并按发动时损失的生命比例提高伤害；屠戮形态结束后才进入血肉熔炉。**原初夜幕**（Primordial Nightfall）使视野半径降至零后逐步恢复，并在期间提高潜行下限，狂暴或已献祭潜行时潜行仍为零；零视野阶段最长约五回合，祈神延长总持续时间。沿用 D-C-087 的“原初”（`god-abil.cc`、`transform.cc`、`player.cc`）。 |
| P1-G15 | `divine_title` 的 Fiendish、Pandemonic、Fruitful、Epochal、Squelcher 分别用“邪魔之徒”“万魔殿行者”“丰饶者”“跨纪元者”“黏湿行者”，可直接用于身份称谓。Damnatio Memoriae 为惠普利亚卡纳零虔诚称号“记忆被抹除者”，沿用 D-C-104 的被动称谓语义，独立于神祇长名“被遗忘者惠普利亚卡纳”。 |
| P1-G16 | **费德哈·马达什**（Fedhas Madash）用于长名、祭坛和神罚来源显示。**混沌古神佐姆**（Xom the Elder Chaos God）用于佐姆的对应加权长名变体。TextDB 继续按英文神祇键查找，佐姆各变体的顺序和权重维持原值（`religion.cc` 的 `god_name`、`database.cc`、`godname.txt`）。 |

`?/A` 和 `?/T` 可按显示名检索并保留英文详情键。能力详情按规范英文名精确解析。
`?/G` 保留神祇列表与快捷键，菜单搜索对中英文短名及长名变体逐项匹配，
并用规范英文键进入详情。紧凑栏的“闪”和“魂”保留动态计数。

trunk 的后续正文复核沿用 D-C-131 至 D-C-134 的定稿译名，描述与实况消息按英文原文的范围翻译。
上表有关瘴气附加效果的提示、护甲仍在喧闹的提示及附近有敌人的状态正文，记录的是 B2b 合并时的写法。
能力和状态的实现边界仍以上表为译者参考。

### D-C-135 — 专名可理解性 B2-c 物品、铭印、固定神器与 Gizmo

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-11
- **Scope**: trunk 基线 `79f3766da0` 与 0.35 基线 `2c93ed7949` 的 P1-I01 至 P1-I10。以下源码机制供译者核对用词，玩家看到的描述和消息按各自英文原文翻译。

| 项目 | 定稿与机制核准 |
|---|---|
| P1-I01 | **意志削弱卷轴**。卷轴与 Demonic Touch 使用的武器铭印都调用 `strip_willpower`，降低意志力至一半，持续时间按各自效果计算（`item-use.cc`、`melee-attack.cc`、`player.cc`、`monster.cc`）。铭印全称、短称及形容词沿用 D-B-016 的**意志削弱**。同机制射线共用该词根，伤害类易伤沿用原术语。此内部铭印通过恶魔之触发挥作用，上游的武器铭印帮助没有独立正文。 |
| P1-I02 | **空白项链**。原文只说项链没有特殊属性。用 `jewellery full name\|nothing` 拼出全名，普通 `nothing` 仍译“虚无”。 |
| P1-I03 | 沿用**玻璃之宝珠**与短称**玻璃**。附魔正文中的“玻璃化”指对敌人造成的效果。 |
| P1-I04 | **凝云扇**。激活时在附近敌人周围生成云雾（`evoke.cc`）。休眠提示与行动统计显示物品全名，`The condenser dries out!` 沿用“冷凝器干涸了！” |
| P1-I05a | 沿用**正能量**，如“正能量之皮甲”和“正能量戒指”。唐纳德对白沿用戒指全名，紧凑栏 `rN+` 仍为“负能抗+”。物品弹窗按英文键读取中文引文。 |
| P1-I05b | **狂焰之宝珠**，短称**狂焰**。此附魔强化火焰魔法并可能在非攻击击杀时引发火焰爆炸；**统御**随护甲技能增强召唤法术的威力和成功率（`player.cc`、`mon-death.cc`、`spl-cast.cc`）。**强光魔杖**以灼热光束致伤致盲，**光辉之头盔**提供照明光环（`spl-book.cc`、`beam.cc`、`areas.cc`）。装备的 command、light 以语境限定。 |
| P1-I06 | 光滑拖鞋的 **滑溜，滑步，** 分别对应检视中的 Slick、Slippery（`art-data.txt`），前者抵抗束缚，后者是一种受击后的滑步。 |
| P1-I07 | **力场骑枪**依据 D-B-023 的 `TYPE: lance`，区分装备与同名法术。骑枪在命中时有机会击退敌人（`art-data.txt`）；`unrand name\|Force Lance` 用于神器显示，英文神器键和法术“力量之矛”沿用原身份。 |
| P1-I08 | 盗贼斗篷的 **安静** 与噪声分级隔离；**梦晶项链**呼应完整水晶，挡下致命伤后变为**梦尘项链**（`spl-goditem.cc`）；**药疗*2**、**药疗**沿用“禁药疗”的紧凑铭文格式，专指药水治疗；佐尔之皮铭文 **\*寒霜减速** 与“代谢冻结”的减速机制相呼应，保留 `*`（`spl-monench.cc`、`art-func.h`）；**守卫长柄刀**对应 `WPN_GLAIVE`；手炮的 **后坐力，** 与检视标题一致；**江湖术士的宝珠**是仿造的宝珠，铭文 **宝珠 诈术** 保留宝珠身份和效果名，检视以“诈术”为标题（`art-data.txt`）。 |
| P1-I09 | **歌唱之剑／赌气之剑／尖叫之剑**。常态和对白自称用“歌唱之剑”，沉默时为“赌气之剑”，张力达到最高档时为“尖叫之剑”（`art-func.h`）。状态切换和读档均保留英文 `ARTEFACT_NAME_KEY`，显示时翻译，Lua 和物品身份比较使用英文。 |
| P1-I10 | Gizmo 的 `@gizmo_modifier@corder` 译作 `@gizmo_modifier@记录仪`，`under` 用双字工程前缀**欠载**。保留 `coptic`、`choric`、`bolic` 原有的“旋翼”“分色”“代谢”及组合占位符（`database/zh/gizmo.txt`）。 |

`?/I` 支持按中英文检索普通物品和固定神器，三态剑名均指向 `Singing Sword`，选择后按英文键读描述。`?/R` 也匹配当前附魔标题。英语查询仍走原名，法术详情单独读取 `Force Lance spell`。

### D-C-136 — 前四批专名语感纠偏与唤起物名称精简

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-12
- **Scope**: 维护者与 Gemini 4 Carbon 复盘 #545、#547、#549、#551 及 D-C-131 后定稿。
合入 D-C-135（#557、#558）后，按维护者确认的选项 B 增补四件唤起物。双线基线为 `chn-trunk: 53b9a1ee59` / `chn-0.35-base: ec5ee390cd`。下列更正适用于两线相同的显示语境，保留原审结论、理由和英文检索键。

| 原文 | 现行译法与适用范围 |
|---|---|
| harm / Harm | 围巾附魔、紧凑铭文、神器和概况恢复“伤害增幅”。“It increases damage dealt and taken.” 指造成和承受的伤害都提高，正文保留两个方向。 |
| Slouch | “惩戒躁进”。“Causes damage to everyone in sight who is moving faster than you, dealing more damage with greater differences in speed.” 受罚的是移动更快者。能力名、神祇说明、无目标确认和攻击确认同译。 |
| Pyrrhic Recollection | “焚烧追忆”。无名氏点燃记忆时，怪物短标 ablaze 为“焚忆”，长标 ablaze with memories 为“追忆燃烧”。 |
| Fulsome Fusillade | “试剂弹幕”。状态灯“弹幕”，短状态“倾泻试剂”，结束提示“你的试剂弹幕结束了。”Salvo 仍为“齐射”。 |
| Cacophony | “群甲喧嚣”点明骚灵驱使多件护甲。恢复提示与能力同名，状态灯和短状态仍用“喧嚣”。 |
| Vex / Vexed | 法术“扰心躁乱”，玩家状态、怪物短标及相关笔记、死亡回顾和佐姆日志用“躁乱”。怪物长标“狂躁乱击”保留被迫攻击之意。 |
| Squelcher | 吉瓦第一阶称号改为“踏泥者”。 |
| wizardry / Wiz | “施法精研”，完整名“施法精研戒指”。FireWiz、IceWiz 及对应形态特征分别为“火焰施法精研”“寒冰施法精研”。大脑变异的 Wiz 也是施法成功率加成。 |
| flagged portal | 堡垒入口名和说明恢复“旗标传送门”。 |
| Slimify / Slime / slimy / Slimifying | 神技仍为“黏液化”。武器或双拳的状态灯“黏液”、短状态“裹满黏液”。玩家自身“黏液化中”在紧凑顶栏用“黏化”，与地面 Liquid“液化”区分。 |
| Finesse | 能力“神速战技”与状态灯“神速”、短状态“攻击神速”同根。 |
| potion of expedience | “经捷药水”。用“经捷”谐拟“经验”，以“捷”暗示一步接敌。随机神器名词库中的 Expedience 另有语境。 |
| phial of floods | “洪水瓶”。 |
| box of beasts | “百兽盒”。 |
| sack of spiders | “蜘蛛袋”。 |
| tin of tremorstones | “震颤石罐”。 |

四件唤起物省去“之”，与雷击杖、幻影镜、凝云扇的命名一致。洪水瓶的瞄准提示使用全名。
震颤石罐投出的单颗石子称“震颤石”，内部法术名 `Tremorstone` 沿用“震石”。

物品名由 `item-name.cc` 组合，概况、铭文与详情沿用同一词根。神技与确认提示经
`ability.cc`、`god-abil.cc` 显示，Slouch 的目标规则见 `is_slouchable` 和 `slouch_damage`。
法术名和状态分别经 `spell_title`、`fill_status_info` 与怪物标记表显示，帮助检索仍以英文键加载正文。

### D-C-137 — 专名可理解性收官批 B2-d，角色机制与怪物称谓

- **Type**: C — Batch ruling
- **Status**: active
- **Date**: 2026-12-12
- **Scope**: 领域四的角色机制、技能头衔、变异和灾祸，以及领域六的怪物名、独特怪物称号和怪物状态。维护者定稿，Gemini 4 Carbon 实施前语感复核。

双线基线为 `chn-trunk: 330d7f2b1c` / `chn-0.35-base: 8a7008b121`。同一显示语境采用下列定稿，本次实施和验证限 trunk，0.35 另行移植。保留历史审阅终态与原审理由。

| 组别 | 英文与现行译法 | 适用范围 |
|---|---|---|
| P1-C01 | Destroyer → 摧毁者，Devastator → 毁灭者 | 咒法五阶依次为咒法师、摧毁者、毁灭者、破灭者、湮灭者。 |
| P1-C02 | disrupted magic → 施法受扰，subdued magic → 魔法受抑 | 区分施法受干扰与魔法威力受抑。 |
| P1-C03 | MP-powered wands → 法力强化魔杖 | 点明消耗法力带来的强化。 |
| P1-C04 | bedevilling → 魔魅妖术 | 恶魔裔加强妖术的变异。 |
| P1-C05 | forlorn → 神缘断绝，initially attractive → 初见牵引 | 分别指不能信神和牵引新见到的生物。 |
| P1-C06 | deformed body → 畸形躯体 | A 屏 “Armour fits poorly on your strangely shaped body.” 对应“护甲在你形状怪异的身体上不合身。” |
| P1-C07 | `mutation\|clarity` → 心智清明，corrupting presence → 腐化气场，inviolate magic → 不破魔法 | 裸键 clarity 仍为“清晰”，保留 TAG 34 项链语境。气场同步到变异说明和消息。 |
| P1-C08 | trickster → 诡术者，`mutation\|acrobatic` → 轻灵身法 | 骚灵 `trickster (+%.1f AC)` 的裸键和状态键均用“诡术”，保留各自的护甲格式。`status\|acrobatic` 仍为“身手敏捷”。 |
| P1-C09 | `mutation\|talons` → 足爪 | `foot\|talons` 仍为“利爪”。 |
| P1-C10 | Warding → 护敌结界 | “Enemies you encounter may be immune to damage from range.” 的受益方是敌人。`bane_name` 套用 `Bane of %s`，显示“护敌结界之灾”。 |
| P1-C11 | Firebug → 玩火者，Merry @Genus@ → 绿林@Genus@，Chief of Staff → 执杖宗师，Crack Shot → 神准射手，Magician → 魔法师，Fetichist 保留拜物者，Evocator → 御器师，Carver → 斩削者，Slicer → 割裂者，Zephyrmancer → 疾风术士 | 与 P1-C01 同用 `skill title` 语境，先查头衔再替换 `@Genus@`，共享裸键不变。 |
| P1-M01 | shadowghast → 暗影怨灵 | 涂鸦中与 shadow 并举时沿用。 |
| P1-M02 | sixfirhy → 西克斯菲 | 名称和随机书名均用音译，避免暗示有六翼。 |
| P1-M03 | sleepcap → 催眠菌 | 孢子使猎物沉睡。 |
| P1-M04 | slymdra → 史莱姆多头蛇 | 保留合成词的两层意象。 |
| P1-M05 | spark wasp → 电弧黄蜂 | 怪物全名。 |
| P1-M06 | wyrmhole → 虫洞蠕龙 | 保留虫洞与蠕龙双关。 |
| P1-M07 | oni incarcerator → 鬼族狱卒 | 标明族属与身份。 |
| P1-M08 | `monster\|shapeshifter` → 变形怪，背景 Shapeshifter 保留变形人 | SourceDB 折叠大小写，怪物名按语境优先查询。击杀后缀、发光变形怪及 protean progenitor 正文同步。职业组 Metamorph 仍为“变形者”。 |
| P1-M09 | erythrospite → 猩红怨血，juggernaut → 破阵巨人，bog body → 沼泽古尸 | spiteful blood 第二级仍同时产生两个猩红怨血。涂鸦保留患者的双关。 |
| P1-M10 | faun → 半羊人，cognitogaunt → 噬智枯尸，ancient zyme → 远古疫瘤，ancient champion → 远古斗士，antique champion → 古董斗士，Blorkula the Orcula → 吸血兽人布洛库拉，deep elf zephyrmancer → 精灵疾风法师 | satyr 正文同步“半羊人”。两种斗士分名，疾风与空气系头衔同根。 |
| P1-M11 | Roxanne, Geomancer Emeritus → 罗克珊，名誉大地术士，Mlioglotl, the Unformed Horror → 姆利奥格洛特尔，未成形的恐怖 | 仅更新 montitle 对应称号，独立人名不变。 |
| P1-M12 | `flag short\|clouds` → 云雾环，anguished → 哀痛，anointable → 可招募，chaos-laced → 混沌浸染，interlaced with chaos → 受混沌浸染 | 环绕怪物的云雾使用短标。梦晶项链 “You dream of clouds” 仍取裸键“云朵”。哀痛和混沌浸染在同机制正文、消息中沿用。 |
| P1-M13 | gnoll bouda → 豺狼人女巫 | C 档按维护者定稿。 |

`mutation_name` 和怪物状态分别沿用 `mutation`、`flag short` / `flag long` 查询。
`?/M`、`?/U`、`?/N` 允许中文显示名和英文键检索，返回英文描述键。
`?/B` 保留分支列表，职业背景由 `get_job_by_name` 识别中英文名，旧存档别名不变。
