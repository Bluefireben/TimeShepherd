#pragma once
#include <type_traits>

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TZipIterator
{
	IterType1 IterPos1;
	IterType2 IterPos2;

public:
	FORCEINLINE TZipIterator(IterType1 IterPos1, IterType2 IterPos2) :
		IterPos1(IterPos1), IterPos2(IterPos2)
	{
	}

	FORCEINLINE TTuple<ElementType1&, ElementType2&> operator*()
	{
		auto El1 = *IterPos1;
		auto El2 = *IterPos2;
		auto Result = TTuple<ElementType1, ElementType2>(El1, El2);
		return Result;
	}

	FORCEINLINE TZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		return *this;
	}

	FORCEINLINE bool operator==(const TZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TConstZipIterator
{
protected:
	IterType1 IterPos1;
	IterType2 IterPos2;

public:
	FORCEINLINE TConstZipIterator(IterType1 IterPos1, IterType2 IterPos2) :
		IterPos1(IterPos1), IterPos2(IterPos2)
	{
	}

	FORCEINLINE TTuple<const ElementType1&, const ElementType2&> operator*()
	{
		auto El1 = *IterPos1;
		auto El2 = *IterPos2;
		auto Result = TTuple<ElementType1, ElementType2>(El1, El2);
		return Result;
	}

	FORCEINLINE TConstZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		return *this;
	}

	FORCEINLINE bool operator==(const TConstZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TConstZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

template <typename T1, typename T2>
class TZipContainer
{
	// Forward declarations of types.
	using IterType1 = decltype(std::declval<T1>().begin());
	using IterType2 = decltype(std::declval<T2>().begin());
	using ElementType1 = decltype(*std::declval<IterType1>());
	using ElementType2 = decltype(*std::declval<IterType2>());

public:
	T1 Container1;
	T2 Container2;

	//Any permutations of lvalue and rvalue references, to accept all kinds of input
	FORCEINLINE TZipContainer(T1& Container1, T2& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TZipContainer(T1& Container1, T2&& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TZipContainer(T1&& Container1, T2& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TZipContainer(T1&& Container1, T2&& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TZipIterator<IterType1, IterType2, ElementType1, ElementType2> begin()
	{
		return TZipIterator<IterType1, IterType2, ElementType1, ElementType2>(Container1.begin(), Container2.begin());
	}

	FORCEINLINE TConstZipIterator<IterType1, IterType2, ElementType1, ElementType2> begin() const
	{
		return TConstZipIterator<IterType1, IterType2, ElementType1, ElementType2>(Container1.begin(), Container2.begin());
	}

	FORCEINLINE TZipIterator<IterType1, IterType2, ElementType1, ElementType2> end()
	{
		return TZipIterator<IterType1, IterType2, ElementType1, ElementType2>(Container1.end(), Container2.end());
	}

	FORCEINLINE TConstZipIterator<IterType1, IterType2, ElementType1, ElementType2> end() const
	{
		return TConstZipIterator<IterType1, IterType2, ElementType1, ElementType2>(Container1.end(), Container2.end());
	}
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TIndexedZipIterator
{
	IterType1 IterPos1;
	IterType2 IterPos2;
	int32 CurIndex;

public:
	FORCEINLINE TIndexedZipIterator(IterType1 IterPos1, IterType2 IterPos2) : IterPos1(IterPos1), IterPos2(IterPos2), CurIndex(0)
	{
	}

	FORCEINLINE TTuple<ElementType1&, ElementType2&, int32> operator*()
	{
		auto El1 = *IterPos1;
		auto El2 = *IterPos2;
		return {El1, El2, CurIndex};
	}

	FORCEINLINE TIndexedZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		++CurIndex;
		return *this;
	}

	FORCEINLINE bool operator==(const TIndexedZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TIndexedZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TConstIndexedZipIterator
{
	IterType1 IterPos1;
	IterType2 IterPos2;
	int32 CurIndex;

public:
	FORCEINLINE TConstIndexedZipIterator(IterType1 IterPos1, IterType2 IterPos2) : IterPos1(IterPos1), IterPos2(IterPos2), CurIndex(0)
	{
	}

	FORCEINLINE TTuple<const ElementType1&, const ElementType2&, int32> operator*()
	{
		const auto El1 = *IterPos1;
		const auto El2 = *IterPos2;
		return {El1, El2, CurIndex};
	}

	FORCEINLINE TConstIndexedZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		++CurIndex;
		return *this;
	}

	FORCEINLINE bool operator==(const TConstIndexedZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TConstIndexedZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TDoubleIndexedZipIterator
{
	IterType1 IterPos1;
	IterType2 IterPos2;
	int32 RowSize;
	int32 CurIndex;

public:
	FORCEINLINE TDoubleIndexedZipIterator(IterType1 IterPos1, IterType2 IterPos2, int32 RowSize) : IterPos1(IterPos1), IterPos2(IterPos2),
		RowSize(RowSize), CurIndex(0)
	{
	}

	FORCEINLINE TTuple<ElementType1&, ElementType2&, FIntVector2> operator*()
	{
		auto El1 = *IterPos1;
		auto El2 = *IterPos2;
		FIntVector2 Index = {CurIndex % RowSize, CurIndex / RowSize};

		return {El1, El2, Index};
	}

	FORCEINLINE TDoubleIndexedZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		++CurIndex;
		return *this;
	}

	FORCEINLINE bool operator==(const TDoubleIndexedZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TDoubleIndexedZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
class TConstDoubleIndexedZipIterator
{
	IterType1 IterPos1;
	IterType2 IterPos2;
	int32 RowSize;
	int32 CurIndex;

public:
	FORCEINLINE TConstDoubleIndexedZipIterator(IterType1 IterPos1, IterType2 IterPos2, int32 RowSize) : IterPos1(IterPos1),
		IterPos2(IterPos2), RowSize(RowSize), CurIndex(0)
	{
	}

	FORCEINLINE TTuple<const ElementType1&, const ElementType2&, FIntVector2> operator*()
	{
		const auto El1 = *IterPos1;
		const auto El2 = *IterPos2;
		FIntVector2 Index = {CurIndex % RowSize, CurIndex / RowSize};

		return {El1, El2, Index};
	}

	FORCEINLINE TConstDoubleIndexedZipIterator& operator++()
	{
		++IterPos1;
		++IterPos2;
		++CurIndex;
		return *this;
	}

	FORCEINLINE bool operator==(const TConstDoubleIndexedZipIterator& Other) const
	{
		return IterPos1 == Other.IterPos1 && IterPos2 == Other.IterPos2;
	}

	FORCEINLINE bool operator!=(const TConstDoubleIndexedZipIterator& Other) const
	{
		return IterPos1 != Other.IterPos1 || IterPos2 != Other.IterPos2;
	}
};

#include "DataStructures/Matrix.h"

template <typename T>
struct TIsTMatrix : std::false_type
{
};

// Specialization for types that are instantiations of TMatrix<>
template <template <typename> class U, typename V>
struct TIsTMatrix<U<V>> : std::is_base_of<TMatrix<V>, U<V>>::type
{
};

template <bool IsMatrix, typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
struct IndexedZipIteratorHelper;

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
struct IndexedZipIteratorHelper<false, IterType1, IterType2, ElementType1, ElementType2>
{
	using IteratorType = TIndexedZipIterator<IterType1, IterType2, ElementType1, ElementType2>;
	using ConstIteratorType = TConstIndexedZipIterator<IterType1, IterType2, ElementType1, ElementType2>;
};

template <typename IterType1, typename IterType2, typename ElementType1, typename ElementType2>
struct IndexedZipIteratorHelper<true, IterType1, IterType2, ElementType1, ElementType2>
{
	using IteratorType = TDoubleIndexedZipIterator<IterType1, IterType2, ElementType1, ElementType2>;
	using ConstIteratorType = TConstDoubleIndexedZipIterator<IterType1, IterType2, ElementType1, ElementType2>;
};

template <typename T1, typename T2>
class TIndexedZipContainer
{
	// Forward declarations of types.
	using IterType1 = decltype(std::declval<T1>().begin());
	using IterType2 = decltype(std::declval<T2>().begin());
	using ElementType1 = decltype(*std::declval<IterType1>());
	using ElementType2 = decltype(*std::declval<IterType2>());

	static constexpr bool IsMatrix = TIsTMatrix<T1>::value;

	using IteratorType = typename IndexedZipIteratorHelper<IsMatrix, IterType1, IterType2, ElementType1, ElementType2>::IteratorType;
	using ConstIteratorType = typename IndexedZipIteratorHelper<
		IsMatrix, IterType1, IterType2, ElementType1, ElementType2>::ConstIteratorType;

public:
	T1 Container1;
	T2 Container2;

	FORCEINLINE TIndexedZipContainer(T1& Container1, T2& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TIndexedZipContainer(T1& Container1, T2&& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TIndexedZipContainer(T1&& Container1, T2& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	FORCEINLINE TIndexedZipContainer(T1&& Container1, T2&& Container2) : Container1(Container1), Container2(Container2)
	{
		checkf(Container1.Num() == Container2.Num(), TEXT("Given containers have inequal length: Container1(%d) != Container2(%d)"),
		       Container1.Num(),
		       Container2.Num());
	}

	template <typename U = T1, typename std::enable_if_t<!TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE IteratorType begin()
	{
		return IteratorType(Container1.begin(), Container2.begin());
	}

	template <typename U = T1, typename std::enable_if_t<TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE IteratorType begin()
	{
		return IteratorType(Container1.begin(), Container2.begin(), Container1.NumRows());
	}

	template <typename U = T1, typename std::enable_if_t<!TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE ConstIteratorType begin() const
	{
		return ConstIteratorType(Container1.begin(), Container2.begin());
	}

	template <typename U = T1, typename std::enable_if_t<TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE ConstIteratorType begin() const
	{
		return ConstIteratorType(Container1.begin(), Container2.begin(), Container1.NumRows());
	}

	template <typename U = T1, typename std::enable_if_t<!TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE IteratorType end()
	{
		return IteratorType(Container1.end(), Container2.end());
	}

	template <typename U = T1, typename std::enable_if_t<TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE IteratorType end()
	{
		return IteratorType(Container1.end(), Container2.end(), Container1.NumRows());
	}

	template <typename U = T1, typename std::enable_if_t<!TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE ConstIteratorType end() const
	{
		return ConstIteratorType(Container1.end(), Container2.end());
	}

	template <typename U = T1, typename std::enable_if_t<TIsTMatrix<U>::value, int>  = 0>
	FORCEINLINE ConstIteratorType end() const
	{
		return ConstIteratorType(Container1.end(), Container2.end(), Container1.NumRows());
	}
};
