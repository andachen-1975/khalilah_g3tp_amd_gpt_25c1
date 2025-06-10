/**
 * @copyright Copyright (c) Quanta Computer Inc.
 *
 * @brief
 * This function implements the OEM 5V standby (STB) control as defined in the H header files,
 * specifically designed for low power system designs. It manages the 5V standby rail to ensure
 * minimal power consumption during system standby states, complying with OEM specifications.
 *
 * @details
 * The function provides mechanisms to enable or disable the 5V standby power supply based on
 * system requirements, contributing to overall energy efficiency. It is intended for use in
 * embedded systems or platforms where low power operation is critical, and is compliant with
 * Quanta's proprietary low power design guidelines.
 *
 * @note
 * This documentation and the associated function are proprietary to Quanta Computer Inc.
 * Unauthorized use or distribution is strictly prohibited.
 */

#ifndef COM_5VSTB_H
#define COM_5VSTB_H

extern void OEM_5VSTB_CTRL(void);

#endif  /* end of COM_5VSTB_H */
