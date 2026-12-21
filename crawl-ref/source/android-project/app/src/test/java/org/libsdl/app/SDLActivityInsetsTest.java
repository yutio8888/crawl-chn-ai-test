package org.libsdl.app;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

public class SDLActivityInsetsTest {
    @Test
    public void hiddenWingsAndDisabledKeyboardLeaveNoReservation() {
        assertEquals(SDLActivity.NONE, SDLActivity.controlMode(true, true, true, true, 0));
        assertEquals(SDLActivity.NONE, SDLActivity.controlMode(true, false, false, false, 0));
        assertEquals(SDLActivity.SIDE_WINGS, SDLActivity.controlMode(true, true, true, false, 0));
        assertEquals(SDLActivity.OVERLAY_FULL_KB,
                SDLActivity.controlMode(true, true, false, false, 240));
        assertEquals(SDLActivity.BOTTOM_DOCK,
                SDLActivity.controlMode(false, true, false, false, 0));
    }

    @Test
    public void cutoutSurvivesFullscreenAndRotation() {
        assertEquals(0, SDLActivity.safeInset(24, 0, true));
        assertEquals(40, SDLActivity.safeInset(24, 40, true));
        assertEquals(48, SDLActivity.safeInset(0, 48, false));
        assertEquals(64, SDLActivity.safeInset(64, 48, false));
    }
}
