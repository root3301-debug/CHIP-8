#pragma once

class device
{
public:
    virtual ~device() = default;

    virtual void reset() noexcept = 0;
};
