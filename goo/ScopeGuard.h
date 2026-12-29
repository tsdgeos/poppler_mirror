//========================================================================
//
// ScopeGuard.h
//
// This file is licensed under the GPLv2 or later
//
// Copyright (C) 2026 Albert Astals Cid <aacid@kde.org>
//
//========================================================================

#ifndef SCOPE_GUARD_H
#define SCOPE_GUARD_H

#include <utility>

// TODO C++26 replace with std::scope_exit
template<typename Function>
struct ScopeGuard
{
    Function lambda;

    explicit ScopeGuard(Function &&f) : lambda(std::move(f)) { }
    ~ScopeGuard() { lambda(); }

    ScopeGuard(const ScopeGuard &) = delete;
    ScopeGuard &operator=(const ScopeGuard &) = delete;
};

#endif
