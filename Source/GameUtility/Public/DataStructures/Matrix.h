#pragma once

#include "CoreMinimal.h"

// TODO(Daniel Zuncke): Comment explaining InitStrategy either here or constructor.
namespace InitializationStrategies
{
	enum EInitializationStrategy { DefaultConstr, Zeroed, Uninitialized };
}

/**
 * 2D TArray<T> wrapper, not resizable.
 *
 * Enables accessing elements by @code Arr[Row][Column]@endcode.
 * Iterator functionality is taken from @code TArray<T>@endcode.
 * For more utility (UE engine container functions) a TArrayView
 * of the backing array can be received from @code GetBackingArrayView()@endcode.
 *
 * Stored continuously in memory.
 *
 * @tparam T Template type.
 */
template <typename T>
class TMatrix
{
	TArray<T> Arr;
	int32 Rows;
	int32 Columns;

public:
	/// Vertical dimensions of backing array.
	int32 NumRows() const { return Rows; }
	/// Horizontal dimensions of backing array.
	int32 NumColumns() const { return Columns; }

	/// @return {NumColumns, NumRows}
	FIntVector2 GetDimensions() const { return {Columns, Rows}; }

	TMatrix() = default;

	TMatrix(const TMatrix& Other)
	{
		Arr = Other.Arr;
		Rows = Other.Rows;
		Columns = Other.Columns;
	}

	FORCEINLINE TMatrix(const int32 Rows, const int32 Columns, TArray<T>& Values) : Arr(Values), Rows(Rows), Columns(Columns)
	{
		checkf(Values.Num() == Rows * Columns,
		       TEXT("Length of Value-Array (%d) does not match the Matrix-Size (%d x %d)"), Values.Num(), Columns, Rows)
	}

	FORCEINLINE TMatrix(const int32 Rows, const int32 Columns, TArray<T>&& Values) : Arr(Values), Rows(Rows), Columns(Columns)
	{
		checkf(Values.Num() == Rows * Columns,
		       TEXT("Length of Value-Array (%d) does not match the Matrix-Size (%d x %d)"), Values.Num(), Columns, Rows)
	}

	TMatrix(const int32 Rows, const int32 Columns, std::initializer_list<T> Values) : Arr(TArray<T>(Values)), Rows(Rows), Columns(Columns)
	{
		checkf(Values.size() == Rows * Columns,
		       TEXT("Length of Value-Array (%d) does not match the Matrix-Size (%d x %d)"), Values.size(), Columns, Rows)
	}

	/**
	 * @param Rows Number of rows.
	 * @param Columns Number of columns.
	 * @param InitStrategy Chose TArray memory initializaton method (see @code TArray<T>.SetNum{,Zeroed,Uninitialized}@endcode).
	 */
	FORCEINLINE TMatrix(const int32 Rows, const int32 Columns,
	                    const InitializationStrategies::EInitializationStrategy InitStrategy = InitializationStrategies::DefaultConstr)
		: Rows(Rows), Columns(Columns)
	{
		const auto Num = Rows * Columns;

		switch (InitStrategy)
		{
		case InitializationStrategies::DefaultConstr:
			Arr.SetNum(Num);
			break;
		case InitializationStrategies::Zeroed:
			Arr.SetNumZeroed(Num);
			break;
		case InitializationStrategies::Uninitialized:
			Arr.SetNumUninitialized(Num);
			break;
		default:
			checkf(0, TEXT("Invalid initialization strategy chosen."))
		}
	}

	/**
	 * @param Size Vector of form: {ColNum, RowNum}
	 * @param InitStrategy Chose TArray memory initializaton method (see @code TArray<T>.SetNum{,Zeroed,Uninitialized}@endcode).
	 */
	explicit TMatrix(const FIntVector2 Size,
	                 const InitializationStrategies::EInitializationStrategy InitStrategy = InitializationStrategies::DefaultConstr)
		: Rows(Size.Y), Columns(Size.X)
	{
		const auto Num = Rows * Columns;

		switch (InitStrategy)
		{
		case InitializationStrategies::DefaultConstr:
			Arr.SetNum(Num);
			break;
		case InitializationStrategies::Zeroed:
			Arr.SetNumZeroed(Num);
			break;
		case InitializationStrategies::Uninitialized:
			Arr.SetNumUninitialized(Num);
			break;
		default:
			checkf(0, TEXT("Invalid initialization strategy chosen."))
		}
	}

	void Empty() { Arr.Empty(); }
	bool IsEmpty() const { return Arr.IsEmpty(); }
	int32 Num() const { return Arr.Num(); }

	FORCEINLINE TArrayView<T> GetBackingArrayView() { return TArrayView<T>(Arr); }
	FORCEINLINE TArrayView<const T> GetBackingArrayView() const { return TArrayView<const T>(Arr); }

	FORCEINLINE typename TArray<T>::TIterator CreateIterator() { return Arr.CreateIterator(); }
	FORCEINLINE typename TArray<T>::TConstIterator CreateConstIterator() { return Arr.CreateConstIterator(); }

	// --- Operators --------------------------------------------------------------------------------------------------------- Operators ---
	FORCEINLINE TArrayView<T> operator[](const int32 Row)
	{
		checkf(Row >= 0 && Row < Rows,
		       TEXT("Out of bounds access: tried to access Row %d, TMatrix.Rows == %d"), Row, Rows)
		return TArrayView<T>(Arr.GetData() + (Row * Columns), Columns);
	}

	FORCEINLINE TArrayView<const T> operator[](const int32 Row) const
	{
		checkf(Row >= 0 && Row < Rows,
		       TEXT("Out of bounds access: tried to access Row %d, TMatrix.Rows == %d"), Row, Rows)
		return TArrayView<const T>(Arr.GetData() + (Row * Columns), Columns);
	}

	FORCEINLINE T& operator[](const FIntVector2 ColRow)
	{
		checkf(ColRow.Y >= 0 && ColRow.Y < Rows,
		       TEXT("Out of bounds access: tried to access Row %d, TMatrix.Rows == %d"), ColRow.Y, Rows)
		checkf(ColRow.X >= 0 && ColRow.X < Columns,
		       TEXT("Out of bounds access: tried to access Column %d, TMatrix.Column == %d"), ColRow.X, Columns)
		return Arr[ColRow.Y * Columns + ColRow.X];
	}

	FORCEINLINE const T& operator[](const FIntVector2 ColRow) const
	{
		checkf(ColRow.Y >= 0 && ColRow.Y < Rows,
		       TEXT("Out of bounds access: tried to access Row %d, TMatrix.Rows == %d"), ColRow.Y, Rows)
		checkf(ColRow.X >= 0 && ColRow.X < Columns,
		       TEXT("Out of bounds access: tried to access Column %d, TMatrix.Column == %d"), ColRow.X, Columns)
		return Arr[ColRow.Y * Columns + ColRow.X];
	}

	/**
	 * Assignment operator. First deletes all currently contained elements and then copies from other matrix.
	 *
	 * Only works for matrices where both @code Rows@endcode and @code Columns@endcode are equal.
	 * This check doesn't exist in release builds (runtime error).
	 * @param Other The source matrix to assign from.
	 */
	TMatrix& operator=(const TMatrix& Other)
	{
		Arr = Other.Arr;
		Rows = Other.Rows;
		Columns = Other.Columns;
		return *this;
	}

	// --- Iterators --------------------------------------------------------------------------------------------------------- Iterators ---
	// Direct use discouraged, enables C++ for-each loops.
	// See documentation of {,r}{begin,end} functions of TArray.
	FORCEINLINE typename TArray<T>::RangedForIteratorType begin() { return Arr.begin(); }
	FORCEINLINE typename TArray<T>::RangedForIteratorType end() { return Arr.end(); }
	FORCEINLINE typename TArray<const T>::RangedForConstIteratorType begin() const { return Arr.begin(); }
	FORCEINLINE typename TArray<const T>::RangedForConstIteratorType end() const { return Arr.end(); }
	FORCEINLINE typename TArray<T>::RangedForReverseIteratorType rbegin() { return Arr.rbegin(); }
	FORCEINLINE typename TArray<T>::RangedForReverseIteratorType rend() { return Arr.rend(); }
	FORCEINLINE typename TArray<const T>::RangedForConstReverseIteratorType rbegin() const { return Arr.rbegin(); }
	FORCEINLINE typename TArray<const T>::RangedForConstReverseIteratorType rend() const { return Arr.rend(); }
};
