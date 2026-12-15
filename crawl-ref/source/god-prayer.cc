#include "AppHdr.h"

#include "god-prayer.h"

#include <cmath>

#include "acquire.h"
#include "artefact.h"
#include "database.h"
#include "describe-god.h"
#include "env.h"
#include "fprop.h"
#include "god-abil.h"
#include "god-item.h"
#include "god-passive.h"
#include "hiscores.h"
#include "invent.h"
#include "item-use.h"
#include "makeitem.h"
#ifdef __ANDROID__
#include "menu.h"
#endif
#include "message.h"
#include "notes.h"
#include "player-equip.h"
#include "prompt.h"
#include "options.h"
#include "religion.h"
#include "shopping.h"
#include "state.h"
#include "stepdown.h"
#include "stringutil.h"
#include "terrain.h"
#include "transform.h"
#include "unwind.h"
#include "xom.h"

string god_prayer_reaction()
{
    const string god = uppercase_first(god_name(you.religion));
    const int rank = god_favour_rank(you.religion);
    const char *reaction =
        (rank == 7) ? T_("exalted by your worship") :
        (rank == 6) ? T_("extremely pleased with you") :
        (rank == 5) ? T_("greatly pleased with you") :
        (rank == 4) ? T_("most pleased with you") :
        (rank == 3) ? T_("pleased with you") :
        (rank == 2) ? T_("aware of your devotion")
                    : T_("noncommittal");

    // Chinese does not need a copula here. Keep the full sentence in one
    // translatable template so a translated character dump never displays
    // the English "is" or "was" between the deity and its reaction.
    return make_stringf(crawl_state.player_is_dead()
                        ? C_("god attitude", "%s was %s.")
                        : C_("god attitude", "%s is %s."),
                        god.c_str(), reaction);
}

#ifdef __ANDROID__
class EcuWorshipMenu : public Menu
{
public:
    EcuWorshipMenu(const vector<god_type> &candidate_gods, const string &prompt)
        : Menu(MF_SINGLESELECT | MF_ARROWS_SELECT | MF_INIT_HOVER),
          confirmed(false),
          gods(candidate_gods)
    {
        set_title(new MenuEntry(prompt, MEL_TITLE));
        for (size_t i = 0; i < gods.size(); ++i)
        {
            const god_type god = gods[i];
            MenuEntry *me = new MenuEntry(god_name(god), MEL_ITEM, 1, 'a' + i);
            me->add_hotkey('A' + i);
            me->on_select = [god](const MenuEntry&)
            {
                describe_god(god);
                return true;
            };
            add_entry(me);
        }

        MenuEntry *yes_me = new MenuEntry(T_("Yes"), MEL_ITEM, 1, 'Y');
        yes_me->add_hotkey('y');
        yes_me->on_select = [this](const MenuEntry&)
        {
            confirmed = true;
            return false;
        };
        add_entry(yes_me);

        MenuEntry *no_me = new MenuEntry(T_("No"), MEL_ITEM, 1, 'N');
        no_me->add_hotkey('n');
        no_me->on_select = [this](const MenuEntry&)
        {
            confirmed = false;
            return false;
        };
        add_entry(no_me);

        set_hovered(static_cast<int>(gods.size()));
    }

    bool confirmed;

protected:
    const vector<god_type> &gods;

    void keyboard_descriptor(ui::InputScreen &screen,
                             std::array<ui::InputAction, 6> &actions,
                             vector<ui::InputAction> &more) override
    {
        screen = ui::InputScreen::CONFIRM;
        actions = {};
        actions[0] = {T_("Yes"), 'Y'};
        actions[1] = {T_("No"), 'N'};
        more.clear();
    }

    bool examine_index(int i) override
    {
        if (i >= 0 && i < static_cast<int>(gods.size()))
            describe_god(gods[i]);
        return true;
    }

    bool process_key(int keyin) override
    {
        switch (keyin)
        {
        case 'y':
        case 'Y':
            confirmed = true;
            return false;
        case 'n':
        case 'N':
        case CK_ESCAPE:
            confirmed = false;
            return false;
        default:
            break;
        }
        return Menu::process_key(keyin);
    }
};
#endif

static bool _prompt_ecu_worship(const vector<god_type> &gods)
{
    vector<string> god_name_list;
    for (size_t i = 0; i < gods.size(); ++i)
    {
        god_name_list.push_back(make_stringf("(%c) %s", char('a' + i),
                                             god_name(gods[i]).c_str()));
    }
    const string god_names = comma_separated_line(god_name_list.begin(),
                                                  god_name_list.end(),
                                                  C_("god choice list", " or "),
                                                  C_("god choice list", ", "));
    const string prompt = make_stringf(
        T_("This altar belongs to %s, but you can't tell which.\n"
           "Press the corresponding letter to learn more about a god, "
           "or press enter to convert or escape to cancel."),
        god_names.c_str());
#ifdef __ANDROID__
    const size_t nl = prompt.find('\n');
    const string title = nl == string::npos ? prompt : prompt.substr(0, nl);
    EcuWorshipMenu menu(gods, title);
    menu.show();
    return menu.confirmed;
#else
    // This should be a proper menu, but I absolutely cannot be bothered with
    // webtiles menu code.
    mprf(MSGCH_PROMPT, "%s", prompt.c_str());
    while (true) {
        flush_prev_message();
        int ch = getch_ck();
        switch (ch)
        {
        case CK_ENTER:
        case 'y':
        case 'Y':
            return true;
        case 'n':
        case 'N':
        case CK_ESCAPE:
        case CK_REDRAW:
            return false;
        default:
            break;
        }
        int god_idx = ch - 'a';
        if (god_idx >= 0 && god_idx < int(gods.size()))
            describe_god(gods[god_idx]);
    }
#endif
}

static bool _pray_ecumenical_altar()
{
    const vector<god_type> gods = get_ecu_gods(you.pos());
    if (!_prompt_ecu_worship(gods))
    {
        canned_msg(MSG_OK);
        return false;
    }
    if (!you_worship(GOD_NO_GOD)
        && !yesno(make_stringf(T_("Really abandon %s for an unknown god?"),
                               god_name(you.religion).c_str()).c_str(),
                  false, 'n'))
    {
        canned_msg(MSG_OK);
        return false;
    }

    // The unknown god might not tolerate our current form or some of our gear.
    // Warn about whatever they might make us give up.
    bool form_at_risk = false;
    bool gear_at_risk = false;
    for (god_type god : gods)
    {
        if (!transformed_player_can_join_god(god))
            form_at_risk = true;
        for (item_def* item : you.equipment.get_slot_items(SLOT_ALL_EQUIPMENT, true))
            if (god_forbids_item(*item, god))
                gear_at_risk = true;
    }

    if (form_at_risk || gear_at_risk)
    {
        const string prompt = form_at_risk && gear_at_risk
            ? T_("Praying here may force you to leave your current form or remove some of your equipment. Pray anyway?")
            : form_at_risk
                ? T_("Praying here may force you to leave your current form. Pray anyway?")
                : T_("Praying here may force you to remove some of your equipment. Pray anyway?");
        if (!yesno(prompt.c_str(), false, 'n'))
        {
            canned_msg(MSG_OK);
            return false;
        }
    }

    const god_type altar_god = *random_iterator(gods);
    dungeon_terrain_changed(you.pos(), altar_for_god(altar_god));
    take_note(Note(NOTE_MESSAGE, 0, 0,
                   "Prayed at the altar of an unknown god."));
    you.turn_is_over = true;
    {
        // Don't check for or charge a Gozag service fee.
        unwind_var<int> fakepoor(you.attribute[ATTR_GOLD_GENERATED], 0);

        string rejection_message =
            cannot_join_god_reason(altar_god, true, false);
        if (!rejection_message.empty())
        {
            mprf(MSGCH_GOD, "%s", rejection_message.c_str());
            return true;
        }

        // Remove our form if the new god forbids it.
        //
        // This will remove any temporary forms on top of the forbidden form,
        // like flux or hostile polymorphs. Possibly we could just call
        // unset_default_form without untransform in that case.
        if (!transformed_player_can_join_god(altar_god))
        {
            mprf(MSGCH_GOD, T_("%s dispels your loathsome form."),
                  uppercase_first(god_name(altar_god)).c_str());
            unset_default_form();
            untransform();
        }

        // Remove gear the chosen god forbids.
        for (item_def* item : you.equipment.get_slot_items(SLOT_ALL_EQUIPMENT, true))
        {
            if (god_forbids_item(*item, altar_god))
            {
                // included in default force_more_message
                mprf(MSGCH_GOD, T_("%s removes %s."),
                    uppercase_first(god_name(altar_god)).c_str(),
                    item->name(DESC_YOUR, false, false, false).c_str());
                unequip_item(*item, false);
            }
        }

        mprf(MSGCH_GOD, T_("%s accepts your prayer!"),
                        god_name(altar_god).c_str());
        if (you_worship(altar_god))
            return true;
        join_religion(altar_god);
    }

    if (you_worship(GOD_RU))
        you.props[RU_SACRIFICE_PROGRESS_KEY] = 9999;
    else if (you_worship(GOD_ASHENZARI))
        you.props[ASHENZARI_CURSE_PROGRESS_KEY] = 9999;
    else if (you_worship(GOD_XOM))
    {
        xom_take_action(XOM_GOOD_JOKE_CONSUMABLE, 0);
        you.attribute[ATTR_XOM_BLESSING_TIMER] -= 50;
    }
    else
        gain_piety(20, 1, false);

    mark_milestone("god.ecumenical", "prayed at an ecumenical altar.");
    return true;
}

/**
 * Attempt to convert to the given god.
 *
 * @return True if the conversion happened, false otherwise.
 */
void try_god_conversion(god_type god)
{
    ASSERT(god != GOD_NO_GOD);

    if (you.has_mutation(MUT_FORLORN))
    {
        mpr(T_("A being of your status worships no god."));
        return;
    }

    if (god == GOD_ECUMENICAL)
    {
        _pray_ecumenical_altar();
        return;
    }

    if (you_worship(GOD_NO_GOD) || god != you.religion)
    {
        // consider conversion
        you.turn_is_over = true;
        // But if we don't convert then god_pitch
        // makes it not take a turn after all.
        god_pitch(god);
    }
    else
    {
        // Already worshipping this god - just print a message.
        // Chinese word order: god name before prayer qualifier
        mprf_p(MSGCH_GOD, T_("You offer a %sprayer to %s."),
               you.cannot_speak() ? T_("silent ") : "",
               god_name(god).c_str());
    }
}

int zin_tithe(const item_def& item, int quant, bool converting)
{
    if (item.tithe_state == TS_NO_TITHE)
        return 0;

    int taken = 0;
    int due = quant += you.attribute[ATTR_TITHE_BASE];
    if (due > 0)
    {
        int tithe = due / 10;
        due -= tithe * 10;
        // Those high enough in the hierarchy get to reap the benefits.
        // You're never big enough to be paid, the top is not having to pay
        // (and even that at 200 piety, for a brief moment until it decays).
        tithe = min(tithe,
                    (you.penance[GOD_ZIN] + MAX_PIETY - you.raw_piety) * 2 / 3);
        if (tithe <= 0)
        {
            // update the remainder anyway
            you.attribute[ATTR_TITHE_BASE] = due;
            return 0;
        }
        taken = tithe;
        you.attribute[ATTR_DONATIONS] += tithe;
        mprf(T_("You pay a tithe of %d gold."), tithe);

        if (item.tithe_state == TS_NO_PIETY) // seen before worshipping Zin
        {
            tithe = 0;
            simple_god_message(T_(" ignores your late donation."));
        }
        // A single scroll can give you more than D:1-18, Lair and Orc
        // together, limit the gains. You're still required to pay from
        // your sudden fortune, yet it's considered your duty to the Church
        // so piety is capped. If you want more piety, donate more!
        //
        // Note that the stepdown is not applied to other gains: it would
        // be simpler, yet when a monster combines a number of gold piles
        // you shouldn't be penalized.
        int denom = 4;
        if (item.props.exists(ACQUIRE_KEY)) // including "acquire any" in vaults
        {
            tithe = stepdown_value(tithe, 10, 10, 50, 50);
            dprf("Gold was acquired, reducing gains to %d.", tithe);
        }
        else
        {
            if (player_in_branch(BRANCH_ORC) && !converting)
            {
                // Another special case: Orc gives simply too much compared to
                // other branches.
                denom *= 2;
            }
            // Avg gold pile value: 10 + depth/2.
            tithe *= 47;
            denom *= 20 + env.absdepth0;
        }
        int gain = tithe * 5;
        gain_piety(gain, denom);
        you.piety_info.record_conduct_like(DID_TITHE, gain, denom);
    }
    you.attribute[ATTR_TITHE_BASE] = due;
    return taken;
}
