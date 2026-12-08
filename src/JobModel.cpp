#include "lcs/JobModel.hpp"

#include <cmath>
#include <utility>

namespace lcs::job
{
    bool Model::addExposure(Exposure exposure)
    {
        if (state_ != State::Draft || exposure.id.empty() ||
            !std::isfinite(exposure.xMm) || !std::isfinite(exposure.yMm) ||
            !std::isfinite(exposure.energy) || !std::isfinite(exposure.focus) ||
            exposure.energy <= 0.0)
            return false;

        for (const auto &existing : exposures_)
            if (existing.id == exposure.id)
                return false;

        exposures_.push_back(std::move(exposure));
        return true;
    }

    bool Model::validate(std::string &error)
    {
        if (state_ != State::Draft && state_ != State::Validated)
        {
            error = "job cannot be validated in its current state";
            return false;
        }
        if (id_.empty())
        {
            error = "job id is empty";
            return false;
        }
        if (exposures_.empty())
        {
            error = "job contains no exposures";
            return false;
        }

        state_ = State::Validated;
        error.clear();
        return true;
    }

    bool Model::queue(std::string &error)
    {
        if (state_ != State::Validated)
        {
            error = "job must be validated before queueing";
            return false;
        }
        state_ = State::Queued;
        error.clear();
        return true;
    }

    bool Model::start(std::string &error)
    {
        if (state_ != State::Queued)
        {
            error = "job must be queued before starting";
            return false;
        }
        state_ = State::Running;
        error.clear();
        return true;
    }

    bool Model::complete(std::string &error)
    {
        if (state_ != State::Running)
        {
            error = "only a running job can be completed";
            return false;
        }
        state_ = State::Completed;
        error.clear();
        return true;
    }

    bool Model::cancel(std::string &error)
    {
        if (state_ == State::Completed || state_ == State::Cancelled || state_ == State::Failed)
        {
            error = "job cannot be cancelled in its current state";
            return false;
        }
        state_ = State::Cancelled;
        error.clear();
        return true;
    }
}
