#define WDT_KEY 0xA5   // Key required by the WDT control register

// Overrides the core's default (which disables the watchdog at start-up), leaving WDT_MR unwritten so setupWatchdog() can configure it once
void watchdogSetup(void) { }

void setupWatchdog() {
  // WDT_MR can only be written once after reset.
  WDT->WDT_MR = WDT_MR_WDD(0xFFF) | // Maximum delta
                WDT_MR_WDFIEN | // Interrupt instead of reset
                WDT_MR_WDV(256 * WDT_TIMEOUT_S); // Slow clock / 128 = 256 Hz
  NVIC_EnableIRQ(WDT_IRQn);

  uint32_t resetType = (RSTC->RSTC_SR & RSTC_SR_RSTTYP_Msk) >> RSTC_SR_RSTTYP_Pos;
  Serial.print("Last reset type RSTTYP = 0b");
  Serial.println(resetType, BIN); // 0b010 = watchdog reset
  Serial.println("Watchdog enabled, " + String(WDT_TIMEOUT_S) + " s timeout");
}

void resetWatchdog() {
  WDT->WDT_CR = WDT_CR_KEY(WDT_KEY) | WDT_CR_WDRSTT;
}

void WDT_Handler(void) {
  WDT->WDT_SR; // Reading the status register clears the interrupt
  Serial.println("Watchdog interrupt triggered!");
}
