#pragma once

#include <cassert>
#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>
#include <version>

namespace acp::core {

namespace detail {

template <class Sig>
class UniqueFunction;

/// Substituto de `std::move_only_function` para bibliotecas padrão que não o têm (REQ-CORE-2).
///
/// Move-only, invocável várias vezes e testável quanto a vazio. Invocar um objeto vazio é
/// erro de programação.
template <class R, class... Args>
class UniqueFunction<R(Args...)> {
public:
    UniqueFunction() noexcept = default;

    // Construtores implícitos de propósito, como em std::move_only_function: lambdas e ponteiros
    // de função viram Callback sem cerimônia.
    UniqueFunction(std::nullptr_t) noexcept {} // NOLINT(google-explicit-constructor)

    template <class F>
        requires(!std::is_same_v<std::remove_cvref_t<F>, UniqueFunction>
                 && std::is_constructible_v<std::decay_t<F>, F>
                 && std::is_invocable_r_v<R, std::decay_t<F>&, Args...>)
    UniqueFunction(F&& fn) { // NOLINT(google-explicit-constructor)
        using Fn = std::decay_t<F>;
        if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
            if (fn == nullptr) {
                return;
            }
        }
        impl_ = std::make_unique<Model<Fn>>(std::forward<F>(fn));
    }

    UniqueFunction(UniqueFunction&&) noexcept = default;
    UniqueFunction& operator=(UniqueFunction&&) noexcept = default;
    UniqueFunction(const UniqueFunction&) = delete;
    UniqueFunction& operator=(const UniqueFunction&) = delete;
    ~UniqueFunction() = default;

    UniqueFunction& operator=(std::nullptr_t) noexcept {
        impl_.reset();
        return *this;
    }

    R operator()(Args... args) {
        assert(impl_ && "acp::core::Callback vazio invocado");
        return impl_->invoke(std::forward<Args>(args)...);
    }

    explicit operator bool() const noexcept { return impl_ != nullptr; }

    friend bool operator==(const UniqueFunction& fn, std::nullptr_t) noexcept { return !fn; }

    void swap(UniqueFunction& other) noexcept { impl_.swap(other.impl_); }

private:
    struct Concept {
        Concept() = default;
        Concept(const Concept&) = delete;
        Concept(Concept&&) = delete;
        Concept& operator=(const Concept&) = delete;
        Concept& operator=(Concept&&) = delete;
        virtual ~Concept() = default;
        virtual R invoke(Args&&... args) = 0;
    };

    template <class Fn>
    struct Model final : Concept {
        template <class G>
            requires(!std::is_same_v<std::remove_cvref_t<G>, Model>)
        explicit Model(G&& fn) // NOLINT(bugprone-forwarding-reference-overload): restrito acima
            : fn_(std::forward<G>(fn)) {}

        R invoke(Args&&... args) override {
            if constexpr (std::is_void_v<R>) {
                std::invoke(fn_, std::forward<Args>(args)...);
            } else {
                return std::invoke(fn_, std::forward<Args>(args)...);
            }
        }

        Fn fn_;
    };

    std::unique_ptr<Concept> impl_;
};

} // namespace detail

// ACP_FORCE_UNIQUE_FUNCTION força o fallback mesmo quando std::move_only_function existe, para
// que os testes cubram as duas implementações (T1.2).
#if defined(__cpp_lib_move_only_function) && !defined(ACP_FORCE_UNIQUE_FUNCTION)
/// Callback move-only usado em toda a API do SDK (REQ-CORE-2).
template <class Sig>
using Callback = std::move_only_function<Sig>;
#else
/// Callback move-only usado em toda a API do SDK (REQ-CORE-2).
template <class Sig>
using Callback = detail::UniqueFunction<Sig>;
#endif

/// Enfileira uma tarefa no contexto serializado da conexão. DEVE ser FIFO (seção 5.1).
///
/// Fornecido pelo host ou pelo adaptador. A tarefa roda depois que a chamada ao executor
/// retorna, nunca dentro dela.
using Executor = Callback<void(Callback<void()>)>;

} // namespace acp::core
