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

#include "mxsvarssession.hh"
#include "mxsvarsfilter.hh"

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

#include <maxscale/protocol/mariadb/mysql.hh>
#include <maxscale/protocol/mariadb/protocol_classes.hh>
#include <maxscale/protocol/mariadb/resultset.hh>
#include <maxscale/version.hh>

namespace
{

bool space(unsigned char c)
{
    return std::isspace(c);
}

/** Normalize SQL: trim, strip trailing ';', lowercase, collapse internal whitespace. */
bool is_maxscale_version_select(std::string_view sql_view)
{
    std::string s(sql_view);

    const auto start = std::find_if(s.begin(), s.end(), [](unsigned char c) {
        return !space(c);
    });
    const auto rstart = std::find_if(s.rbegin(), s.rend(), [](unsigned char c) {
        return !space(c);
    });
    if (rstart == s.rend())
    {
        return false;
    }
    auto end = rstart.base();
    if (start >= end)
    {
        return false;
    }
    s.assign(start, end);

    while (!s.empty() && s.back() == ';')
    {
        s.pop_back();
        while (!s.empty() && space((unsigned char)s.back()))
        {
            s.pop_back();
        }
    }

    std::string norm;
    norm.reserve(s.size());
    bool pending_space = false;
    for (unsigned char uc : s)
    {
        if (space(uc))
        {
            pending_space = true;
        }
        else
        {
            if (pending_space && !norm.empty())
            {
                norm.push_back(' ');
            }
            pending_space = false;
            norm.push_back((char)std::tolower(uc));
        }
    }

    return norm == "select @@maxscale_version";
}

uint64_t filter_client_capabilities(MXS_SESSION* session)
{
    return static_cast<MYSQL_session*>(session->protocol_data())->full_capabilities();
}
}

MxsVarsSession::MxsVarsSession(MXS_SESSION* pSession, SERVICE* pService, const MxsVarsFilter* pFilter)
    : maxscale::FilterSession(pSession, pService)
    , m_filter(*pFilter)
{
}

MxsVarsSession::~MxsVarsSession() = default;

MxsVarsSession* MxsVarsSession::create(MXS_SESSION* pSession, SERVICE* pService, const MxsVarsFilter* pFilter)
{
    return new MxsVarsSession(pSession, pService, pFilter);
}

bool MxsVarsSession::routeQuery(GWBUF&& packet)
{
    if (mariadb::is_com_query(packet))
    {
        const std::string sql = get_sql_string(packet);
        if (is_maxscale_version_select(sql))
        {
            const uint64_t caps = filter_client_capabilities(&session());
            auto rset = ResultSet::create({"@@maxscale_version"}, caps);
            rset->add_row({MAXSCALE_VERSION});
            set_response(rset->as_buffer());
            return true;
        }
    }

    return mxs::FilterSession::routeQuery(std::move(packet));
}
