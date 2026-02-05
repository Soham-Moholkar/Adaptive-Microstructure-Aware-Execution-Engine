#ifndef SIM_TYPES_HPP
#define SIM_TYPES_HPP

namespace sim {

/**
 * @brief Represents the desired strategic action from a trading strategy.
 * 
 * This is the INTENT level - what the strategy wants to do.
 * The actual execution (HOW to do it) is determined later by the
 * ExecutionPolicyRouter based on microstructure conditions.
 */
enum class DesiredAction {
    ENTER_LONG,  // Want to establish or add to a long position
    EXIT_LONG,   // Want to close or reduce a long position
    HOLD         // No action desired at this time
};

} // namespace sim

#endif // SIM_TYPES_HPP
