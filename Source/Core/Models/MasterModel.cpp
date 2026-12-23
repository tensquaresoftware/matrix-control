#include <cstring>

#include "MasterModel.h"

#include "Core/Models/PackedFieldCodec.h"

namespace Core
{

    namespace
    {
        // Oberheim Master bytes 165 (Bank Lock) and 168 (Group Mode) store the flag
        // in bit 7 only. Hardware dumps use 0x80 / 0x82 / 0x83 when Bank Lock is on,
        // and 0x00 / 0x04 / 0x09 when it is off.
        constexpr int kBankLockOffset = 165;
        constexpr int kGroupModeOffset = 168;
        constexpr juce::uint8 kMsbFlagMask = 0x80;

        bool isMsbOnlyChoiceOffset(int sysExOffset) noexcept
        {
            return sysExOffset == kBankLockOffset || sysExOffset == kGroupModeOffset;
        }
    }

    void MasterModel::loadFrom(const juce::uint8* packedData) noexcept
    {
        jassert(packedData != nullptr);
        std::memcpy(buffer_.data(), packedData, kBufferSize);
    }

    int MasterModel::getValue(const PluginDescriptors::IntParameterDescriptor& descriptor) const
    {
        const size_t offset = PackedFieldCodec::safeOffset(descriptor.sysExOffset, kBufferSize);
        return PackedFieldCodec::decodeField(buffer_[offset], descriptor.minValue, descriptor.maxValue);
    }

    void MasterModel::setValue(const PluginDescriptors::IntParameterDescriptor& descriptor, int value)
    {
        const size_t offset = PackedFieldCodec::safeOffset(descriptor.sysExOffset, kBufferSize);
        buffer_[offset] = PackedFieldCodec::encodeField(value, descriptor.minValue, descriptor.maxValue);
    }

    int MasterModel::getChoiceIndex(const PluginDescriptors::ChoiceParameterDescriptor& descriptor) const
    {
        const int lastIndex = juce::jmax(0, descriptor.choices.size() - 1);
        const size_t offset = PackedFieldCodec::safeOffset(descriptor.sysExOffset, kBufferSize);

        if (isMsbOnlyChoiceOffset(descriptor.sysExOffset))
            return (buffer_[offset] & kMsbFlagMask) != 0 ? 1 : 0;

        return juce::jlimit(0, lastIndex, static_cast<int>(buffer_[offset]));
    }

    void MasterModel::setChoiceIndex(const PluginDescriptors::ChoiceParameterDescriptor& descriptor, int index)
    {
        const int lastIndex = juce::jmax(0, descriptor.choices.size() - 1);
        const size_t offset = PackedFieldCodec::safeOffset(descriptor.sysExOffset, kBufferSize);
        const int clamped = juce::jlimit(0, lastIndex, index);

        if (isMsbOnlyChoiceOffset(descriptor.sysExOffset))
        {
            if (clamped != 0)
                buffer_[offset] = static_cast<juce::uint8>(buffer_[offset] | kMsbFlagMask);
            else
                buffer_[offset] = static_cast<juce::uint8>(buffer_[offset] & static_cast<juce::uint8>(~kMsbFlagMask));
            return;
        }

        buffer_[offset] = static_cast<juce::uint8>(clamped);
    }

}
