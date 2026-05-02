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
#include <maxscale/filter.hh>

class MxsVarsFilter;

class MxsVarsSession : public maxscale::FilterSession
{
public:
    ~MxsVarsSession() override;

    static MxsVarsSession* create(MXS_SESSION* pSession, SERVICE* pService, const MxsVarsFilter* pFilter);

    bool routeQuery(GWBUF&& packet) override;

    bool clientReply(GWBUF&& packet, const mxs::ReplyRoute& down, const mxs::Reply& reply) override
    {
        return mxs::FilterSession::clientReply(std::move(packet), down, reply);
    }

private:
    MxsVarsSession(MXS_SESSION* pSession, SERVICE* pService, const MxsVarsFilter* pFilter);

    MxsVarsSession(const MxsVarsSession&) = delete;
    MxsVarsSession& operator=(const MxsVarsSession&) = delete;

    const MxsVarsFilter& m_filter;
};
