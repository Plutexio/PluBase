//
// Created by Plutex on 1/3/26.
//

#ifndef PLUBASE_PLUUUID_H
#define PLUBASE_PLUUUID_H
#include "PluBase/Base.h"
#include "PluSTL/String/String.h"

namespace Plu
{
	using PluUUIDType = UInt64;

	//0 is invalid UUID
	class PLUBASE_API PluUUID
	{
		PluUUIDType mUUID;
	public:
		// A new random id. Safe to call on any thread.
		PluUUID();
		PluUUID(PluUUIDType UUID);
		PluUUID(const PluUUID& other);
		~PluUUID() = default;

		bool operator ==(const PluUUID& other) const { return (mUUID == other.mUUID); }
		bool operator ==(const PluUUIDType& other) const { return (mUUID == other); }
		bool operator !=(const PluUUIDType& other) const { return (mUUID != other); }
		bool operator !=(const PluUUID& other) const { return (mUUID != other.mUUID); }
		PluUUID& operator =(const PluUUID& other);
		operator PluUUIDType() const { return (mUUID); }

		[[nodiscard]] inline String toString() const
		{
			return String::FromInt(mUUID);
		}

		[[nodiscard]] inline PluUUIDType getUUID() const { return mUUID; }

		[[nodiscard]] inline bool isValid() const { return mUUID != 0; }

	};
}

#endif //PLUBASE_PLUUUID_H