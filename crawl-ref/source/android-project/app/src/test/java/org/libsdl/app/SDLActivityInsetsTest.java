package org.libsdl.app;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

public class SDLActivityInsetsTest {
    @Test
    public void cutoutSurvivesFullscreenAndRotation() {
        assertEquals(0, SDLActivity.safeInset(24, 0, true));
        assertEquals(40, SDLActivity.safeInset(24, 40, true));
        assertEquals(48, SDLActivity.safeInset(0, 48, false));
        assertEquals(64, SDLActivity.safeInset(64, 48, false));
    }
}
