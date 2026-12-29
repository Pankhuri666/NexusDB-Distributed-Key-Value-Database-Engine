

#pragma once

#include <iterator>
#include <list>
#include <random>

namespace Policy
{
	template<typename Key>
	class Random
	{
	private:
		std::list<Key> key_storage;

		template<typename Iterator>
		Iterator select_randomly(Iterator begin, size_t size) const
		{
			static std::random_device rd;
			static std::mt19937 gen(rd());
			static std::uniform_int_distribution<long> distrib(0, static_cast<long>(size) - 1);

			std::advance(begin, distrib(gen));
			return begin;
		}

	public:
		Random() = default;
		~Random() = default;

		void clear() { key_storage.clear(); }
		void insert(const Key& key) { key_storage.emplace_back(key); }
		void touch (const Key& key) { (void)key; }
		void erase (const Key& key) { key_storage.remove(key); }

		const Key& replace_candidate() const { return *select_randomly(key_storage.begin(), key_storage.size()); }
	};
}
