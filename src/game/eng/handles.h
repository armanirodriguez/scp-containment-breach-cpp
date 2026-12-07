#pragma once

// Typed engine handles (docs/ARCHITECTURE.md 8). A handle is the int that the engine handed out, in a type that
// says what it refers to. eng/api.h takes and returns these types; bbapi.h, underneath, takes the ints.
namespace eng {
template <class Tag>
struct Handle {
	int id = 0;
	constexpr Handle() = default;
	constexpr explicit Handle(int h) : id(h) {}
	constexpr operator int() const { return id; } // transition only; removed at the end of M43
	constexpr explicit operator bool() const { return id != 0; }
	friend constexpr bool operator==(Handle, Handle) = default;
};
struct Entity : Handle<struct EntityTag> {
	using Handle::Handle;
};
struct Camera : Entity {
	using Entity::Entity;
};
struct Light : Entity {
	using Entity::Entity;
};
using Texture = Handle<struct TextureTag>;
using Brush = Handle<struct BrushTag>;
using Surface = Handle<struct SurfaceTag>;
using Image = Handle<struct ImageTag>;
using Font = Handle<struct FontTag>;
using Sound = Handle<struct SoundTag>;
using Channel = Handle<struct ChannelTag>;
using Bank = Handle<struct BankTag>;
using File = Handle<struct FileTag>;
} // namespace eng

namespace audio {
// What LoadSound_Strict hands out: the Blitz handle of a Sound object of StrictLoads (audio/types.h), which
// loads and frees the engine sound behind it, not an engine sound.
using SoundId = eng::Handle<struct SoundIdTag>;
} // namespace audio
