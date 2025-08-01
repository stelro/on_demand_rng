#pragma once

#include <random>
#include <type_traits>
#include <cassert>

template <typename T>
class RNG {
public:

	using engine_t = std::mt19937;
	using dist_t = std::conditional_t<
		std::is_integral_v<T>,
		std::uniform_int_distribution<T>,
		std::uniform_real_distribution<T>
	>;

	class iterator {
	public:
		using value_type = T;
		using reference = T&;
		using pointer = T*;
		using difference_type = std::ptrdiff_t;
		using iterator_category = std::input_iterator_tag;

		iterator(engine_t* eng, dist_t* dist, std::size_t remaning) 
			: eng_(eng), dist_(dist), remaning_(remaning) { }

		// Generate a fresh random value
		value_type operator*() const {
			return (*dist_)(*eng_);
		}
		// Prefix increment: consume one
		iterator& operator ++() {
			if (remaning_ > 0) --remaning_;
			return *this;
		}
		// Postfix increment
		iterator operator ++(int) {
			iterator tmp = *this;
			++*this;
			return tmp;
		}
		bool operator ==(const iterator& other) const {
			return remaning_  == other.remaning_;
		}
		bool operator !=(const iterator& other) const {
			return !(*this == other);
		}

	private:
		engine_t* eng_;
		dist_t* dist_;
		std::size_t remaning_;
	};

public:
	RNG(std::size_t count, T low, T high)
		: engine_(std::random_device{}()) 
		, distribution_(low, high)
		, count_(count)
	{
		assert(count != 0 && "count can't be 0");
		assert(low < high && "low can't be greater than high");
	}

	RNG(const RNG&) = delete;
	RNG& operator =(const RNG&) = delete;
	RNG(RNG&&) = default;
	RNG& operator =(RNG&&) = default;

	iterator begin() { return iterator(&engine_, &distribution_, count_); }
	iterator end() { return iterator(&engine_, &distribution_, 0); }
	const iterator begin() const { return iterator(&engine_, &distribution_, count_); }
	const iterator end() const { return iterator(&engine_, &distribution_, 0); }

	std::size_t size() const { return count_; }
private:
	engine_t engine_;
	dist_t distribution_;
	std::size_t count_;
};

