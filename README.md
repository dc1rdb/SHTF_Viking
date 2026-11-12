# SHTF_Viking
Geiger counter pulses illuminating a uranium glass figurine

After getting a beautiful uranium glass Viking figurine from uranshop.cz (special thanks to Tonda and Radek), I came up with this little project. I t consists of a readily available and inexpensive Geiger counter module from DFRobot (any other Geiger counter will work, too) and an ESP8255 Node MCU for pulse processing and driving a UV LED through an IRLZ34 MOSFET to illuminate the figurine.

At normal background radiation levels, the Viking irregularly flashes green a few times per minute.

If the Viking is illuminated continuously, sh*t has hit the fan (or one of your "friends" may have placed some rather spicy uranium ore nearby).

------------------------------------------------------------------------


Input wiring: 
- Geiger counter active-low pulse output → INPUT_PIN

Output wiring: 
- UV LED (+) → Positive Power Supply (via your current-limiting resistor).
- UV LED (-) → IRLZ34N Drain (Center pin).
- IRLZ34N Source (Right pin) → Common GND.
- IRLZ34N Gate (Left pin) → 220 Ω resistor → OUTPUT_PIN.
