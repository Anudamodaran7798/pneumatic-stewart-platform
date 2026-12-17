"""Offline illustration of the single-cylinder logic from the design slides.

This is a reconstruction for the portfolio, not the embedded sketch. It
models discrete decisions only. No ports, valves, or hardware are accessed.
"""
from math import isfinite


def choose_state(target: float, measured: float, tolerance: float) -> str:
    """Compare target and feedback in the same units using an inclusive band."""
    if not all(map(isfinite, (target, measured, tolerance))) or tolerance < 0:
        raise ValueError("Use finite inputs and a nonnegative tolerance.")
    error = target - measured
    if abs(error) <= tolerance:
        return "hold"
    return "extend" if error > 0 else "retract"


# Port names follow the design presentation. Tuples are (bottom, top).
PORT_STATES = {
    "extend": ("pressurize", "exhaust"),
    "hold": ("closed", "closed"),
    "retract": ("exhaust", "pressurize"),
}


if __name__ == "__main__":
    # Example ADC readings around the same band as the Arduino sketch.
    print("feedback   decision   bottom port    top port")
    for sample in (480, 503, 504, 512, 520, 521, 550):
        state = choose_state(target=512, measured=sample, tolerance=8)
        bottom, top = PORT_STATES[state]
        print(f"{sample:>8}   {state:<10} {bottom:<14} {top}")
