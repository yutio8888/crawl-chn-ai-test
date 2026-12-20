package org.develz.crawl;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;

import android.content.pm.ActivityInfo;
import android.view.View;
import org.junit.Test;
import java.util.HashSet;
import java.util.Set;

public class DCSSKeyboardLandscapeTest {
    @Test
    public void orientationFollowsUserByDefault() {
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER, DungeonCrawlStoneSoup.orientationFor(0));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER, DungeonCrawlStoneSoup.orientationFor(-1));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER_PORTRAIT,
                DungeonCrawlStoneSoup.orientationFor(1));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER_LANDSCAPE,
                DungeonCrawlStoneSoup.orientationFor(2));
    }

    @Test
    public void fourRowsPreserveEveryFixedKeyExactlyOnce() {
        Set<Integer> keys = new HashSet<>();
        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 3; ++col)
                assertTrue(keys.add(DCSSKeyboard.wingKeyIndex(0, row, col)));
        for (int row = 0; row < 2; ++row)
            for (int col = 0; col < row + 2; ++col)
                assertTrue(keys.add(DCSSKeyboard.wingKeyIndex(1, row, col)));
        for (int key = 0; key < 17; ++key) assertTrue(keys.contains(key));
        assertEquals(14, DCSSKeyboard.wingKeyIndex(0, 0, 0));
        assertEquals(6, DCSSKeyboard.wingKeyIndex(0, 2, 1));
        assertEquals(10, DCSSKeyboard.wingKeyIndex(1, 1, 2));
    }

    @Test
    public void measuredThirdLineMovesActionsIntoMore() {
        assertEquals(6, 2 * DCSSKeyboard.wingColumns(2));
        assertEquals(4, 2 * DCSSKeyboard.wingColumns(3));
        assertEquals(R.string.keyboard_more, DCSSKeyboard.contextLabelResource(
                18, 3, DCSSKeyboard.INPUT_MORE_KEY));
        assertEquals(6, 2 * DCSSKeyboard.wingColumns(1));
    }

    @Test
    public void wingsRespectRequestedHeightAndSafeArea() {
        assertEquals(56, DCSSKeyboard.wingRowHeight(56, 48, 320));
        assertEquals(64, DCSSKeyboard.wingRowHeight(56, 64, 320));
        assertEquals(48, DCSSKeyboard.wingRowHeight(56, 48, 192));
        assertEquals(40, DCSSKeyboard.wingRowHeight(56, 48, 160));
    }

    @Test
    public void onlyLandscapeNonTextDropsToolbarSpace() {
        for (int context : new int[] {DCSSKeyboard.CONTEXT_GAME, DCSSKeyboard.CONTEXT_NAVIGATION}) {
            assertEquals(View.GONE, DCSSKeyboard.toolbarVisibility(true, context));
            assertEquals(View.INVISIBLE, DCSSKeyboard.toolbarVisibility(false, context));
        }
        for (int context : new int[] {DCSSKeyboard.CONTEXT_TEXT, DCSSKeyboard.CONTEXT_NUMBER})
            assertEquals(View.VISIBLE, DCSSKeyboard.toolbarVisibility(true, context));
    }
}
