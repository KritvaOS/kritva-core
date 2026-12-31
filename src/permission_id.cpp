//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : permission_id.cpp
// Description : Permission identifier implementation.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-006
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <kritva/core/security/permission_id.hpp>

#include "security_syntax.hpp"

namespace kritva::core::security {

Result<PermissionId> PermissionId::parse(std::string_view text) {
    if (!detail::is_identifier(text, max_length)) {
        return Result<PermissionId>::failure(Error{
            ErrorCode::INVALID_ARGUMENT, ErrorSeverity::ERROR, {}, {},
            "permission identifier must be 1 to 128 characters from A-Z a-z 0-9 . _ : -"});
    }
    return Result<PermissionId>::success(PermissionId{text});
}

} // namespace kritva::core::security
