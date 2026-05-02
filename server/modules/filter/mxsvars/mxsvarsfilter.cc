/*
 * Copyright (c) 2026 MariaDB plc, Finnish Branch
 *
 * Use of this software is governed by the Business Source License included
 * in the LICENSE.TXT file and at www.mariadb.com/bsl11.
 *
 * Change Date: 2027-09-09
 *
 * On the date above, in accordance with the Business Source License, use
 * of this software will be governed by version 2 or later of the General
 * Public License.
 */

#define MXB_MODULE_NAME "mxsvars"

#include "mxsvarsfilter.hh"
#include "mxsvarssession.hh"

#include <maxscale/modinfo.hh>

namespace
{
mxs::config::Specification s_spec(MXB_MODULE_NAME, mxs::config::Specification::FILTER);
}

MxsVarsFilter::Config::Config(const std::string& name)
    : mxs::config::Configuration(name, &s_spec)
{
}

MxsVarsFilter::MxsVarsFilter(const std::string& name)
    : m_config(name)
{
}

MxsVarsFilter* MxsVarsFilter::create(const char* zName)
{
    return new MxsVarsFilter(zName);
}

std::shared_ptr<mxs::FilterSession> MxsVarsFilter::newSession(MXS_SESSION* pSession, SERVICE* pService)
{
    return std::shared_ptr<mxs::FilterSession>(MxsVarsSession::create(pSession, pService, this));
}

json_t* MxsVarsFilter::diagnostics() const
{
    return m_config.to_json();
}

uint64_t MxsVarsFilter::getCapabilities() const
{
    return RCAP_TYPE_NONE;
}

extern "C" MXS_MODULE* MXS_CREATE_MODULE()
{
    static MXS_MODULE info =
    {
        mxs::MODULE_INFO_VERSION,
        MXB_MODULE_NAME,
        mxs::ModuleType::FILTER,
        mxs::ModuleStatus::GA,
        MXS_FILTER_VERSION,
        "Returns SELECT @@maxscale_version locally without forwarding to backends.",
        "V1.0.0",
        RCAP_TYPE_NONE,
        &mxs::FilterApi<MxsVarsFilter>::s_api,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        &s_spec,
    };

    return &info;
}
