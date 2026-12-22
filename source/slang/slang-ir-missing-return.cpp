// ir-missing-return.cpp
#include "slang-ir-missing-return.h"

#include "core/slang-type-text-util.h"
#include "slang-compiler.h"
#include "slang-ir-insts.h"
#include "slang-ir.h"
#include "slang-rich-diagnostics.h"

namespace Slang
{

class DiagnosticSink;
struct IRModule;

// Returns false if compilation target does not allow and errors out(i.e. during downstream
// compilation) on missing returns.
static bool doesTargetAllowMissingReturns(CodeGenTarget target)
{
    if (isKhronosTarget(target) || isWGPUTarget(target))
    {
        return false;
    }

    return true;
}

static void diagnoseMissingReturn(
    IRMissingReturn* missingReturn,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    bool is202cOrLater,
    IRBuilder* builder)
{
    if (is202cOrLater)
    {
        // A module compiled as Slang 202c or later must return in all cases no matter which
        // target it is compiled for, so the error does not name one.
        sink->diagnose(Diagnostics::MissingReturnError{
            .targetSuffix = String(),
            .location = missingReturn->sourceLoc,
        });

        // The compilation already failed, so the function can no longer fall through. Replace
        // the terminator so that later passes (including the link-time run of this check)
        // cannot report this function again.
        builder->setInsertBefore(missingReturn);
        builder->emitUnreachable();
        missingReturn->removeAndDeallocate();
        return;
    }

    if (doesTargetAllowMissingReturns(target))
    {
        if (diagnoseWarning)
        {
            sink->diagnose(Diagnostics::MissingReturn{.location = missingReturn->sourceLoc});
        }
    }
    else
    {
        StringBuilder targetSuffix;
        targetSuffix << " for target '"
                     << TypeTextUtil::getCompileTargetName(SlangCompileTarget(target)) << "'";
        sink->diagnose(Diagnostics::MissingReturnError{
            .targetSuffix = targetSuffix.produceString(),
            .location = missingReturn->sourceLoc,
        });
    }
}

static void checkForMissingReturnsRec(
    IRInst* inst,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    bool is202cOrLater,
    IRBuilder* builder)
{
    if (auto code = as<IRGlobalValueWithCode>(inst))
    {
        for (auto block : code->getBlocks())
        {
            auto terminator = block->getTerminator();

            if (auto missingReturn = as<IRMissingReturn>(terminator))
            {
                diagnoseMissingReturn(
                    missingReturn,
                    sink,
                    target,
                    diagnoseWarning,
                    is202cOrLater,
                    builder);
            }
        }
    }

    for (auto childInst : inst->getDecorationsAndChildren())
    {
        checkForMissingReturnsRec(childInst, sink, target, diagnoseWarning, is202cOrLater, builder);
    }
}

void checkForMissingReturns(
    IRModule* module,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    bool is202cOrLater)
{
    // Look for any `missingReturn` instructions
    IRBuilder builder(module);
    checkForMissingReturnsRec(
        module->getModuleInst(),
        sink,
        target,
        diagnoseWarning,
        is202cOrLater,
        &builder);
}

} // namespace Slang
