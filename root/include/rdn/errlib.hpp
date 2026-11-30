#pragma once
//
// Created by cppearl on 16.11.2026.
//
#include "fundamentals.hpp"
#include <concepts>
#include <utility>
#include <exception>
#include <string_view>

namespace rdn::errlib::intern
{
	template<typename T>
	concept C_ErrorCodeEnumT = std::is_scoped_enum_v<T> && std::is_same_v<std::underlying_type_t<T>, uint32>;

	template<typename T>
	concept C_ErrorCodeType =  C_ErrorCodeEnumT<T> || std::is_same_v<uint32, T>;

	class ExceptionBase : public std::exception
	{
	private:
		const uint32		code;
		std::string			message;
	protected:
		[[nodiscard]] static std::string getLocaleByCode(uint32 err_code);
	public:
		ExceptionBase() = delete;
		explicit ExceptionBase(std::string_view msg, uint32 err_code);
		~ExceptionBase() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] uint32 getCode() const noexcept;
	};

	template<C_ErrorCodeType auto ERROR_CODE_PARAM>
	class Exception : public ExceptionBase
	{
	public:
		explicit Exception(const std::string_view msg) : ExceptionBase(msg, std::to_underlying(ERROR_CODE_PARAM))
		{

		}
		~Exception() override = default;
		[[nodiscard]] static std::string locale()
		{
			return ExceptionBase::getLocaleByCode(std::to_underlying(ERROR_CODE_PARAM));
		}
	};
}
namespace rdn::errlib
{
	enum class E_ErrorCode : uint32
	{
		MISSING_ENGINE_CONFIG_FILE = 1,
		MISSING_LOCALE_ENTRY,
		VIDEO_UNAVAILABLE,
		NO_AVAILABLE_MEMORY,
		GRAPHICAL_STACK_NO_AVAILABLE_VIDEO_MEMORY,
		GRAPHICAL_STACK_BACKEND_API_DEBUG,
		GRAPHICAL_STACK_RENDER_GRAPH_VALIDATION_FAILURE,
		GRAPHICAL_STACK_VULKAN_SYSTEM_CONNECTION_FAILURE,
		GRAPHICAL_STACK_VULKAN_UNSUPPORTED,
		GRAPHICAL_STACK_VULKAN_UNKNOWN_ERROR,
		MISSING_FILE,
		FILE_CREATION_FAILURE,
		FILE_OPEN_FAILURE
	};

	using Exception_NoAvailableMemory								= intern::Exception<E_ErrorCode::NO_AVAILABLE_MEMORY>;
	using Exception_MissingEngineConfigFile							= intern::Exception<E_ErrorCode::MISSING_ENGINE_CONFIG_FILE>;
	using Exception_MissingLocaleEntry								= intern::Exception<E_ErrorCode::MISSING_LOCALE_ENTRY>;
	using Exception_MissingFile										= intern::Exception<E_ErrorCode::MISSING_FILE>;
	using Exception_VideoUnavailable								= intern::Exception<E_ErrorCode::VIDEO_UNAVAILABLE>;
	using Exception_GraphicalStack_NoAvailableVideoMemory			= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_NO_AVAILABLE_VIDEO_MEMORY>;
	using Exception_GraphicalStack_BackendAPIDebug					= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_BACKEND_API_DEBUG>;
	using Exception_GraphicalStack_RenderGraphValidationFailure		= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_RENDER_GRAPH_VALIDATION_FAILURE>;
	using Exception_GraphicalStack_Vulkan_SystemConnectionFailure	= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_VULKAN_SYSTEM_CONNECTION_FAILURE>;
	using Exception_GraphicalStack_Vulkan_Unsupported				= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_VULKAN_UNSUPPORTED>;
	using Exception_GraphicalStack_Vulkan_UnknownError				= intern::Exception<E_ErrorCode::GRAPHICAL_STACK_VULKAN_UNKNOWN_ERROR>;
	using Exception_FileCreationFailure								= intern::Exception<E_ErrorCode::FILE_CREATION_FAILURE>;
	using Exception_FileOpenFailure									= intern::Exception<E_ErrorCode::FILE_OPEN_FAILURE>;
}