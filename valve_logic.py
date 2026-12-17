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
    # Illustrative readings in arbitrary common units, not test measurements.
    print("feedback   decision   bottom port    top port")
    for sample in (35, 47, 48, 50, 52, 53, 65):
        state = choose_state(target=50, measured=sample, tolerance=2)
        bottom, top = PORT_STATES[state]
        print(f"{sample:>8}   {state:<10} {bottom:<14} {top}")
