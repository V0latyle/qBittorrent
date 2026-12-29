/*
 * Bittorrent Client using Qt and libtorrent.
 * Copyright (C) 2026  Vladimir Golovnev <glassez@yandex.ru>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 */

#include <QObject>
#include <QTest>

#include "base/bittorrent/sharelimits.h"

using namespace BitTorrent;

class TestShareLimits final : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(TestShareLimits)

public:
    TestShareLimits() = default;

private slots:
    void testLayeredModeRequiresAllStages() const
    {
        const ShareLimits limits {
            .ratioLimit = 2,
            .seedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .inactiveSeedingTimeLimit = 30,
            .minSeeds = 5,
            .mode = ShareLimitsMode::Layered
        };

        QVERIFY(!isShareLimitReached(limits, 2, 0, 30, 4));
        QVERIFY(!isShareLimitReached(limits, 1, 0, 30, 5));
        QVERIFY(!isShareLimitReached(limits, 2, 0, 29, 5));
        QVERIFY(isShareLimitReached(limits, 2, 0, 30, 5));
    }

    void testDisabledMinimumSeedsDoesNotBlockLayeredMode() const
    {
        const ShareLimits limits {
            .ratioLimit = 2,
            .seedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .inactiveSeedingTimeLimit = 30,
            .minSeeds = NO_MIN_SEEDS,
            .mode = ShareLimitsMode::Layered
        };

        QVERIFY(isShareLimitReached(limits, 2, 0, 30, -1));
    }

    void testDisabledSecondaryAndPrimaryLimitsAreIgnored() const
    {
        const ShareLimits limits {
            .ratioLimit = NO_RATIO_LIMIT,
            .seedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .inactiveSeedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .minSeeds = 5,
            .mode = ShareLimitsMode::Layered
        };

        QVERIFY(!isShareLimitReached(limits, 0, 0, 0, 4));
        QVERIFY(isShareLimitReached(limits, 0, 0, 0, 5));
    }

    void testAllDisabledLimitsDoNotTriggerLayeredMode() const
    {
        const ShareLimits limits {
            .ratioLimit = NO_RATIO_LIMIT,
            .seedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .inactiveSeedingTimeLimit = NO_SEEDING_TIME_LIMIT,
            .minSeeds = NO_MIN_SEEDS,
            .mode = ShareLimitsMode::Layered
        };

        QVERIFY(!isShareLimitReached(limits, 0, 0, 0, 100));
    }

    void testMinimumSeedsParticipatesInMatchModes() const
    {
        const ShareLimits anyLimits {
            .minSeeds = 5,
            .mode = ShareLimitsMode::MatchAny
        };
        const ShareLimits allLimits {
            .minSeeds = 5,
            .mode = ShareLimitsMode::MatchAll
        };

        QVERIFY(isShareLimitReached(anyLimits, 0, 0, 0, 5));
        QVERIFY(!isShareLimitReached(allLimits, 0, 0, 0, 4));
        QVERIFY(isShareLimitReached(allLimits, 0, 0, 0, 5));
    }

    void testZeroMinimumSeedsIsAlreadyReached() const
    {
        const ShareLimits limits {
            .minSeeds = 0,
            .mode = ShareLimitsMode::MatchAny
        };

        QVERIFY(isShareLimitReached(limits, 0, 0, 0, -1));
    }
};

QTEST_APPLESS_MAIN(TestShareLimits)

#include "testsharelimits.moc"
