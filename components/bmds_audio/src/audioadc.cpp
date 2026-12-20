/**
 * @file      audioadc.cpp
 * @copyright Jason Howard. All rights reserved.
 *
 * SPDX-License-Identifier: MIT
 * See LICENSE file in the project root folder for license information.
 *
 * A capture chip's frame to the device's raw inputs (devplan/audio.md §29): portable, host-tested.
 */

#include <bmds/audioadc.h>

BMDS_NAMESPACE_BEGIN

namespace {

        template <typename Word>
        void convert(const CaptureLayout &l, const Word *in, size_t frames, float *raw, float scale) {
                for (size_t f = 0; f < frames; ++f, in += l.slots, raw += CaptureLayout::Inputs)
                        for (size_t i = 0; i < CaptureLayout::Inputs; ++i)
                                raw[i] = l.slotOf[i] == CaptureLayout::Absent ? 0.0f : float(in[l.slotOf[i]]) * scale;
                return;
        }

} // namespace

void CaptureLayout::toRaw(const void *data, size_t frames, float *raw) const {
        if (slotBits == 32)
                convert(*this, static_cast<const int32_t *>(data), frames, raw, 1.0f / 2147483648.0f);
        else
                convert(*this, static_cast<const int16_t *>(data), frames, raw, 1.0f / 32768.0f);
        return;
}

BMDS_NAMESPACE_END
