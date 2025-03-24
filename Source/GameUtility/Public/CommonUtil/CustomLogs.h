// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Logging/LogMacros.h"
#include "Logging/StructuredLog.h"

// @formatter:off
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleGeneral, Display, All)
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleCore, Display, All)
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleConstruction, Display, All)
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleDebug, Display, All)
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleEditor, Display, All)
GAMEUTILITY_API DECLARE_LOG_CATEGORY_EXTERN(LogCycleInput, Display, All)
// @formatter:on

/* Log Helpers:

LOG                 - UE_LOG(...)
LOG_RETURN          - UE_LOG(...); return;
LOG_RETURN_VALUE    - UE_LOG(...); return Value;
LOGFMT              - UE_LOGFMT(...)
LOGFMT_RETURN       - UE_LOGFMT(...); return;
LOGFMT_RETURN_VALUE - UE_LOGFMT(...); return Value;
*/

//TODO LogReturn + Value and LogFmtReturn + Value are all deprecated. Use LogError to declare failure instead

#define LOG(CategoryName, Verbosity, Format, ...) \
	UE_LOG(CategoryName, Verbosity, \
	       TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
	       ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__))

#define LOG_DEBUG(Format, ...) \
	do \
	{ \
		UE_LOG(LogTemp, Warning, \
		TEXT(Format), ##__VA_ARGS__) \
	} while (0);

#define LOG_DEBUG_VERBOSE(Format, ...) \
	do \
	{ \
		LOG(LogTemp, Warning, \
		Format, ##__VA_ARGS__) \
	} while (0);

#define LOG_RETURN(CategoryName, Verbosity, Format, ...) \
	do \
	{ \
		UE_LOG(CategoryName, Verbosity, \
		       TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
		       ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)) \
		return ; \
	} while (0);

#define LOG_RETURN_VALUE(CategoryName, Verbosity, Value, Format, ...) \
	do \
	{ \
		UE_LOG(CategoryName, Verbosity, \
		       TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
		       ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)) \
		return Value; \
	} while (0);

#define LOGFMT(CategoryName, Verbosity, Format, ...) \
	UE_LOGFMT(CategoryName, Verbosity, \
	          Format TEXT(" [File:{internal__FILE__}] [Line: {intenal__LINE__}]"), \
	          ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__));

#define LOGFMT_RETURN(CategoryName, Verbosity, Format, ...) \
	do \
	{ \
		UE_LOGFMT(CategoryName, Verbosity, \
		          Format TEXT(" [File:{internal__FILE__}] [Line: {intenal__LINE__}]"), \
		          ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)); \
		return ; \
	} while (0);

#define LOGFMT_RETURN_VALUE(CategoryName, Verbosity, Value, Format, ...) \
	do \
	{ \
		UE_LOGFMT(CategoryName, Verbosity, Value, \
		   Format TEXT(" [File:{internal__FILE__}] [Line: {intenal__LINE__}]"), \
		   ##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)); \
		return Value; \
	} while (0);

#define LOG_ERROR(CategoryName, Format, ...) \
	UE_LOGFMT(CategoryName, Error, \
	TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
	##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__))

#define LOG_ERROR_RETURN(CategoryName, Format, ...) \
	do \
	{ \
	UE_LOGFMT(CategoryName, Error, \
	TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
	##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)) \
	return ; \
	} while (0);

#define LOG_ERROR_RETURN_VALUE(CategoryName, Value, Format, ...) \
	do \
	{ \
	UE_LOGFMT(CategoryName, Error, \
	TEXT(Format) TEXT(" [File:%hs] [Line: %llu]"), \
	##__VA_ARGS__, __FILE__, static_cast<uint64>(__LINE__)) \
	return Value; \
	} while (0);

#define CUSTOM_ERROR(Format, ...) \
	do \
	{ \
	checkf(false, TEXT(Format), ##__VA_ARGS__) \
	return; \
	} while (0);
