package org.develz.crawl;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

public class DCSSKeyboardSemanticStyleTest {

    @Test
    public void moreSentinelAlwaysUsesMagicStyle() {
        for (int screen = 0; screen <= 19; ++screen) {
            for (int slot = 0; slot < 6; ++slot) {
                assertEquals("screen=" + screen + " slot=" + slot,
                        DCSSKeyboard.STYLE_MAGIC,
                        DCSSKeyboard.semanticGroupForContextKey(
                                screen, slot, DCSSKeyboard.INPUT_MORE_KEY));
            }
        }
    }

    @Test
    public void gameScreenClassifiesSixSlotsByActionDomain() {
        final int game = 18;
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(game, 0, '5'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(game, 1, 'q'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(game, 2, 'r'));
        assertEquals(DCSSKeyboard.STYLE_COMBAT,
                DCSSKeyboard.semanticGroupForContextKey(game, 3, 'f'));
        assertEquals(DCSSKeyboard.STYLE_MAGIC,
                DCSSKeyboard.semanticGroupForContextKey(game, 4, 'z'));
        assertEquals(DCSSKeyboard.STYLE_MAGIC,
                DCSSKeyboard.semanticGroupForContextKey(game, 5, 'a'));
    }

    @Test
    public void targetingScreenHighlightsConfirmAndTargetNavigation() {
        final int target = 4;
        assertEquals(DCSSKeyboard.STYLE_COMBAT,
                DCSSKeyboard.semanticGroupForContextKey(target, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(target, 1, 27));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(target, 2, '-'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(target, 3, '+'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(target, 4, '.'));
    }

    @Test
    public void confirmScreenSeparatesYesNoAndAlways() {
        final int confirm = 5;
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(confirm, 0, 'Y'));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(confirm, 1, 'N'));
        assertEquals(DCSSKeyboard.STYLE_COMBAT,
                DCSSKeyboard.semanticGroupForContextKey(confirm, 2, 'A'));
    }

    @Test
    public void mapFeatureTravelAndInventoryScreensClassifyNavigationAndConfirm() {
        // Inventory (1)
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(1, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(1, 1, 27));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(1, 2, '<'));

        // Level map (7)
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(7, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(7, 1, 27));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(7, 2, '<'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(7, 3, '>'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(7, 4, 9));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(7, 5, '^'));

        // Feature description (13)
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(13, 2, '<'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(13, 3, '>'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(13, 4, '['));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(13, 2, 'o'));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(13, 1, 27));

        // Interlevel travel (15)
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(15, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(15, 1, 27));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(15, 2, 9));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(15, 3, '*'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(15, 4, '_'));
    }

    @Test
    public void godQuiverAndShoutScreensUseSemanticHighlights() {
        // God join (12)
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(12, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(12, 2, '!'));

        // Quiver (17)
        assertEquals(DCSSKeyboard.STYLE_MAGIC,
                DCSSKeyboard.semanticGroupForContextKey(17, 3, '&'));
        assertEquals(DCSSKeyboard.STYLE_MAGIC,
                DCSSKeyboard.semanticGroupForContextKey(17, 4, '^'));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(17, 2, '*'));

        // Shout / Orders (19)
        assertEquals(DCSSKeyboard.STYLE_COMBAT,
                DCSSKeyboard.semanticGroupForContextKey(19, 1, 'a'));
        assertEquals(DCSSKeyboard.STYLE_EXPLORE,
                DCSSKeyboard.semanticGroupForContextKey(19, 2, 'r'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(19, 0, 't'));
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(19, 3, 's'));
    }

    @Test
    public void unknownScreensFallbackToBronzeConfirmAndNeutralOtherwise() {
        assertEquals(DCSSKeyboard.STYLE_BRONZE,
                DCSSKeyboard.semanticGroupForContextKey(0, 0, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(0, 1, 13));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(0, 1, 27));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(10, 2, '/'));
        assertEquals(DCSSKeyboard.STYLE_NEUTRAL,
                DCSSKeyboard.semanticGroupForContextKey(99, 0, 'x'));
    }
}
