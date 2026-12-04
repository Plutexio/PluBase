//
// Created by Plutex on 1/3/26.
//
#include "PluBase/PluUUID.h"

#include <random>

namespace
{
	// One generator per thread, so ids can be made on any thread without locking. Seeded with
	// 256 bits: ids are saved to disk, and with a 32-bit seed two threads or two launches could
	// draw the same sequence. Separate from PluRandom, whose Seed() would make ids repeat.
	std::mt19937_64& UuidEngine()
	{
		thread_local std::mt19937_64 engine = [] {
			std::random_device device;
			std::seed_seq seed{device(), device(), device(), device(),
			                   device(), device(), device(), device()};
			return std::mt19937_64(seed);
		}();
		return engine;
	}
}

Plu::PluUUID::PluUUID()
{
	do {
		mUUID = UuidEngine()();
	} while (mUUID == 0);
}

Plu::PluUUID::PluUUID(PluUUIDType UUID)
{
	mUUID = UUID;
}

Plu::PluUUID::PluUUID(const PluUUID& other)
{
	mUUID = other.mUUID;
}

Plu::PluUUID& Plu::PluUUID::operator=(const PluUUID& other)
{
	mUUID = other.mUUID;
	return *this;
}