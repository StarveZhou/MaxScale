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

#pragma once

#include <maxscale/ccdefs.hh>
#include <maxscale/config2.hh>
#include <maxscale/filter.hh>
#include <maxscale/protocol/mariadb/module_names.hh>
#include <set>
#include <string>

class MxsVarsSession;

class MxsVarsFilter : public mxs::Filter
{
public:
    MxsVarsFilter(const MxsVarsFilter&) = delete;
    MxsVarsFilter& operator=(const MxsVarsFilter&) = delete;

    class Config : public mxs::config::Configuration
    {
    public:
        explicit Config(const std::string& name);
    };

    static MxsVarsFilter* create(const char* zName);

    std::shared_ptr<mxs::FilterSession> newSession(MXS_SESSION* pSession, SERVICE* pService) override;

    json_t* diagnostics() const override;

    uint64_t getCapabilities() const override;

    mxs::config::Configuration& getConfiguration() override
    {
        return m_config;
    }

    std::set<std::string> protocols() const override
    {
        return {MXS_MARIADB_PROTOCOL_NAME};
    }

private:
    explicit MxsVarsFilter(const std::string& name);

    Config m_config;
};
