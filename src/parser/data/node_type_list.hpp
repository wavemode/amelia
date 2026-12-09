#pragma once

#include <cstdint>

#include "util/data/list.hpp"
#include "util/data/option.hpp"
#include "util/data/string.hpp"

#include "builtin/data/builtin_kind.hpp"
#include "lexer/data/token_type.hpp"
#include "source/data/declaration_visibility.hpp"

namespace amelia {

using NodeId = int32_t;

struct ModuleNode {
  Option<NodeId> name;
  Option<List<NodeId>> decls;
};

struct EmptyStmtNode {};

struct IdentifierNode {
  bool raw;
  String contents;
};

struct StringLiteralNode {
  bool raw;
  String contents;
};

struct StringLiteralSeriesNode {
  List<NodeId> literals;
};

struct CharLiteralNode {
  String contents;
};

struct NumberLiteralNode {
  String contents;
};

struct OperatorIdentAddNode {};

struct OperatorIdentSubNode {};

struct OperatorIdentStarNode {};

struct OperatorIdentDivNode {};

struct OperatorIdentModNode {};

struct OperatorIdentIncNode {};

struct OperatorIdentDecNode {};

struct OperatorIdentEqNode {};

struct OperatorIdentNeqNode {};

struct OperatorIdentGtNode {};

struct OperatorIdentLtNode {};

struct OperatorIdentGteNode {};

struct OperatorIdentLteNode {};

struct OperatorIdentNotNode {};

struct OperatorIdentAndNode {};

struct OperatorIdentOrNode {};

struct OperatorIdentBitwiseNotNode {};

struct OperatorIdentAmpersandNode {};

struct OperatorIdentBitwiseOrNode {};

struct OperatorIdentBitwiseXorNode {};

struct OperatorIdentLeftShiftNode {};

struct OperatorIdentRightShiftNode {};

struct OperatorIdentAssignNode {};

struct OperatorIdentAddAssignNode {};

struct OperatorIdentSubAssignNode {};

struct OperatorIdentMulAssignNode {};

struct OperatorIdentDivAssignNode {};

struct OperatorIdentModAssignNode {};

struct OperatorIdentBitwiseAndAssignNode {};

struct OperatorIdentBitwiseOrAssignNode {};

struct OperatorIdentBitwiseXorAssignNode {};

struct OperatorIdentLeftShiftAssignNode {};

struct OperatorIdentRightShiftAssignNode {};

struct OperatorIdentIxNode {};

struct OperatorIdentFuncallNode {};

struct OperatorIdentIxAssignNode {};

struct OperatorIdentAsNode {
  NodeId type;
};

struct OperatorIdentifierNode {
  NodeId op;
};

struct OperatorFunctionDeclNode {
  NodeId operator_ident;
  NodeId signature;
  Option<NodeId> body;
};

struct UnderscorePatternNode {};

struct IdentifierPatternNode {
  NodeId identifier;
  Option<NodeId> type_annotation;
};

struct ArrayPatternNode {
  List<NodeId> elements;
};

struct TuplePatternNode {
  List<NodeId> elements;
};

struct StructFieldPatternNode {
  Option<NodeId> pattern;
  NodeId field;
};

struct StructPatternNode {
  List<NodeId> elements;
};

struct InitializerNode {
  NodeId pattern;
  Option<NodeId> expr;
};

struct LetDeclNode {
  List<NodeId> inits;
};

struct ConstDeclNode {
  List<NodeId> inits;
};

struct PreIncrementStmtNode {
  NodeId target;
};

struct PostIncrementStmtNode {
  NodeId target;
};

struct PreDecrementStmtNode {
  NodeId target;
};

struct PostDecrementStmtNode {
  NodeId target;
};

struct ParenthesizedExprNode {
  List<NodeId> exprs;
};

struct ArrayExprNode {
  Option<NodeId> size;
  bool infer_size;
  bool is_const;
  NodeId type_expr;
  Option<List<NodeId>> elements;
};

struct BlockExprNode {
  List<NodeId> stmts;
};

struct WithAssignmentNode {
  NodeId var;
  NodeId expr;
};

struct WithExprNode {
  List<NodeId> args;
  NodeId body;
};

struct WithStmtNode {
  List<NodeId> args;
  NodeId body;
};

struct KeyValueEntryNode {
  NodeId key;
  NodeId value;
};

struct ExprStmtNode {
  NodeId expr;
};

struct AssignmentStmtNode {
  NodeId target;
  NodeId expr;
};

struct AddAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct SubAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct MulAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct DivAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct ModAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct LeftShiftAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct RightShiftAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct BitwiseAndAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct BitwiseOrAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct BitwiseXorAssignStmtNode {
  NodeId target;
  NodeId expr;
};

struct AnonymousStructLiteralNode {
  List<NodeId> entries;
};

struct AnonymousStructTypeNode {
  List<NodeId> entries;
};

struct AggregateInitNode {
  NodeId type;
  List<NodeId> entries;
};

struct IfStmtNode {
  List<NodeId> introductory_decls;
  NodeId condition;
  NodeId then_branch;
  Option<NodeId> else_branch;
};

struct IfExprNode {
  List<NodeId> introductory_decls;
  NodeId condition;
  NodeId then_branch;
  NodeId else_branch;
};

struct CatchClauseNode {
  NodeId exc_type;
  Option<NodeId> var;
  NodeId body;
};

struct TryExprNode {
  NodeId try_block;
  List<NodeId> catch_clauses;
  Option<NodeId> else_branch;
};

struct TryStmtNode {
  NodeId try_block;
  List<NodeId> catch_clauses;
  Option<NodeId> else_branch;
};

struct WhenClauseItemNode {
  bool is;
  NodeId expr;
};

struct WhenClauseNode {
  List<NodeId> items;
  NodeId body;
};

struct WhenExprNode {
  List<NodeId> introductory_decls;
  NodeId expr;
  List<NodeId> clauses;
  Option<NodeId> else_expr;
};

struct WhenStmtNode {
  List<NodeId> introductory_decls;
  NodeId expr;
  List<NodeId> clauses;
  Option<NodeId> else_stmt;
};

struct StaticExprNode {
  NodeId expr;
};

struct StaticStmtNode {
  NodeId stmt;
};

struct OrExprNode {
  NodeId left;
  NodeId right;
};

struct AndExprNode {
  NodeId left;
  NodeId right;
};

struct BitwiseOrExprNode {
  NodeId left;
  NodeId right;
};

struct BitwiseAndExprNode {
  NodeId left;
  NodeId right;
};

struct BitwiseXorExprNode {
  NodeId left;
  NodeId right;
};

struct EqualsExprNode {
  NodeId left;
  NodeId right;
};

struct NotEqualsExprNode {
  NodeId left;
  NodeId right;
};

struct GreaterEqualsExprNode {
  NodeId left;
  NodeId right;
};

struct LessEqualsExprNode {
  NodeId left;
  NodeId right;
};

struct GreaterExprNode {
  NodeId left;
  NodeId right;
};

struct LessExprNode {
  NodeId left;
  NodeId right;
};

struct LeftShiftExprNode {
  NodeId left;
  NodeId right;
};

struct RightShiftExprNode {
  NodeId left;
  NodeId right;
};

struct AddExprNode {
  NodeId left;
  NodeId right;
};

struct SubtractExprNode {
  NodeId left;
  NodeId right;
};

struct MultiplyExprNode {
  NodeId left;
  NodeId right;
};

struct DivideExprNode {
  NodeId left;
  NodeId right;
};

struct ModuloExprNode {
  NodeId left;
  NodeId right;
};

struct RefExprNode {
  bool is_const;
  bool is_move;
  NodeId expr;
};

struct AwaitExprNode {
  NodeId expr;
};

struct NotExprNode {
  NodeId expr;
};

struct BitwiseNotExprNode {
  NodeId expr;
};

struct DerefExprNode {
  bool is_const;
  NodeId expr;
};

struct PositiveExprNode {
  NodeId expr;
};

struct NegateExprNode {
  NodeId expr;
};

struct EllipsisExprNode {
  NodeId expr;
};

struct DollarSignExprNode {
  NodeId expr;
};

struct FieldAccessExprNode {
  NodeId object;
  NodeId field;
};

struct NumericFieldAccessExprNode {
  NodeId object;
  String field;
};

struct AsExprNode {
  NodeId expr;
  NodeId type;
};

struct IsExprNode {
  NodeId expr;
  NodeId type;
};

struct IndexingExprNode {
  NodeId object;
  List<NodeId> indices;
};

struct IndexNode {
  Option<NodeId> name;
  NodeId value;
};

struct FunctionArgumentNode {
  Option<NodeId> name;
  NodeId expr;
};

struct FunctionCallExprNode {
  NodeId callee;
  List<NodeId> args;
};

struct ScopeResolutionExprNode {
  NodeId scope;
  NodeId name;
};

struct ThrowStmtNode {
  Option<NodeId> expr;
};

struct ForInStmtNode {
  List<NodeId> introductory_decls;
  NodeId pattern;
  NodeId iterable;
  NodeId body;
};

struct WhileStmtNode {
  List<NodeId> introductory_decls;
  NodeId condition;
  NodeId body;
};

struct ContinueStmtNode {};

struct LabelStmtNode {
  NodeId label;
};

struct GotoStmtNode {
  NodeId label;
};

struct ReturnStmtNode {
  Option<NodeId> expr;
};

struct FunctionParameterNode {
  bool variadic;
  NodeId name;
  Option<NodeId> type;
  Option<NodeId> default_value;
};

struct ImplicitParameterListNode {
  List<NodeId> parameters;
};

enum class FunctionCaptureKind : uint8_t {
  Move,
  Copy,
  Ref,
  ConstRef,
  MoveRef,
};

struct FunctionSignatureCaptureDesignatorNode {
  Option<FunctionCaptureKind> kind;
  Option<NodeId> var;
  Option<NodeId> expr;
};

struct FunctionSignatureCaptureDesignatorListNode {
  List<NodeId> captures;
};

struct FunctionSignatureNode {
  Option<NodeId> generic_parameter_list;
  List<NodeId> parameters;
  Option<NodeId> implicit_parameter_list;
  Option<NodeId> capture_list;
  Option<NodeId> return_type;
};

struct FunctionBodyNode {
  Option<NodeId> expr;
  Option<List<NodeId>> stmts;
  bool is_default;
  bool is_deleted;
};

struct FunctionDeclNode {
  NodeId name;
  NodeId signature;
  Option<NodeId> body;
};

struct FunctionExprNode {
  NodeId signature;
  Option<NodeId> body;
};

struct LambdaExprNode {
  List<NodeId> parameters;
  NodeId body;
};

struct TypeDeclNode {
  NodeId name;
  Option<NodeId> generic_parameter_list;
  Option<NodeId> type_expr;
};

struct ClassStaticDeclNode {
  NodeId decl;
};

struct ClassConstDeclNode {
  NodeId decl;
};

struct ClassFieldNode {
  NodeId name;
  Option<NodeId> type;
  Option<NodeId> initializer;
};

struct BaseTypeListNode {
  List<NodeId> base_classes;
};

struct ClassDeclNode {
  NodeId name;
  Option<NodeId> generic_parameter_list;
  Option<NodeId> base_class_list;
  Option<NodeId> header_decls;
  Option<NodeId> implicit_parameter_list;
  Option<NodeId> body;
};

struct ClassHeaderDeclsNode {
  List<NodeId> decls;
};

struct ClassBodyNode {
  List<NodeId> decls;
};

struct ClassHeaderFieldDeclNode {
  Option<NodeId> name;
  NodeId type;
  Option<NodeId> default_value;
};

struct ClassHeaderConstDeclNode {
  NodeId decl;
};

struct ConceptDeclNode {
  NodeId name;
  Option<NodeId> generic_parameter_list;
  Option<NodeId> base_concept_list;
  Option<NodeId> implicit_parameter_list;
  Option<NodeId> body;
};

struct GenericParameterNode {
  bool is_const;
  NodeId name;
  Option<NodeId> constraint;
  Option<NodeId> default_value;
};

struct TypeConstraintNode {
  NodeId type;
  Option<NodeId> constraint;
};

struct GenericParameterListNode {
  Option<List<NodeId>> parameters;
  Option<List<NodeId>> additional_constraints;
};

struct BooleanLiteralNode {
  bool value;
};

struct ThisLiteralNode {};

struct SuperLiteralNode {};

struct ThisTypeNode {};

struct ClassConstructorNode {
  NodeId name;
  NodeId signature;
  Option<NodeId> body;
};

struct ClassDestructorNode {
  NodeId name;
  NodeId signature;
  Option<NodeId> body;
};

struct VisibilityNode {
  DeclarationVisibility visibility;
  Option<NodeId> scope;
  NodeId decl;
};

struct CopyExprNode {
  NodeId expr;
};

struct MoveExprNode {
  NodeId expr;
};

struct ImplicitDeclNode {
  NodeId name;
  Option<NodeId> type;
};

struct ClassBodyImplicitDeclNode {
  NodeId decl;
};

struct OpenDeclNode {
  NodeId decl;
};

struct OverrideDeclNode {
  NodeId decl;
};

struct DefaultDeclNode {
  NodeId decl;
};

struct DefaultLiteralNode {};

struct AsyncDeclNode {
  NodeId decl;
};

struct ImplTypeExprNode {
  NodeId type;
};

struct AnyTypeExprNode {
  NodeId type;
};

struct ConstTypeExprNode {
  NodeId expr;
};

struct AsyncExprNode {
  NodeId expr;
};

struct BuiltinTypeNode {
  BuiltinKind kind;
};

struct BitIntTypeNode {
  bool is_signed;
};

struct ImportDeclNode {
  NodeId module;
  Option<List<NodeId>> items;
  Option<NodeId> hiding_clause;
  Option<NodeId> alias;
};

struct ImportItemNode {
  NodeId name;
  Option<NodeId> alias;
};

struct ImportItemWildcardNode {};

struct ImportHidingClauseNode {
  List<NodeId> hidden_items;
};

struct RecordDeclNode {
  NodeId decl;
};

struct UnionDeclNode {
  NodeId name;
  Option<NodeId> generic_parameter_list;
  Option<NodeId> body;
};

struct EnumDeclNode {
  NodeId name;
  Option<NodeId> repr_type;
  Option<NodeId> base_type_list;
  List<NodeId> variants;
};

struct EnumVariantNode {
  NodeId name;
  Option<NodeId> value;
};

struct AnnotationNode {
  NodeId name;
  Option<List<NodeId>> args;
  NodeId stmt;
};

struct TypeOfExprNode {
  NodeId expr;
};

struct BreakStmtNode {};

struct QuestionMarkExprNode {
  NodeId expr;
};

struct ExclamationMarkExprNode {
  NodeId expr;
};

struct SealedDeclNode {
  NodeId decl;
};

struct MutDeclNode {
  NodeId decl;
};

struct AbstractDeclNode {
  NodeId decl;
};

struct TypeFieldNode {};

#define NODE_TYPE_LIST                                                                             \
  X(ModuleNode)                                                                                    \
  X(IdentifierNode)                                                                                \
  X(EmptyStmtNode)                                                                                 \
  X(UnderscorePatternNode)                                                                         \
  X(IdentifierPatternNode)                                                                         \
  X(ArrayPatternNode)                                                                              \
  X(TuplePatternNode)                                                                              \
  X(StructFieldPatternNode)                                                                        \
  X(StructPatternNode)                                                                             \
  X(InitializerNode)                                                                               \
  X(LetDeclNode)                                                                                   \
  X(ConstDeclNode)                                                                                 \
  X(StringLiteralNode)                                                                             \
  X(StringLiteralSeriesNode)                                                                       \
  X(CharLiteralNode)                                                                               \
  X(NumberLiteralNode)                                                                             \
  X(ParenthesizedExprNode)                                                                         \
  X(ArrayExprNode)                                                                                 \
  X(BlockExprNode)                                                                                 \
  X(WithAssignmentNode)                                                                            \
  X(WithExprNode)                                                                                  \
  X(WithStmtNode)                                                                                  \
  X(KeyValueEntryNode)                                                                             \
  X(AnonymousStructLiteralNode)                                                                    \
  X(AnonymousStructTypeNode)                                                                       \
  X(AggregateInitNode)                                                                             \
  X(ExprStmtNode)                                                                                  \
  X(IfStmtNode)                                                                                    \
  X(IfExprNode)                                                                                    \
  X(CatchClauseNode)                                                                               \
  X(TryExprNode)                                                                                   \
  X(TryStmtNode)                                                                                   \
  X(WhenClauseItemNode)                                                                            \
  X(WhenClauseNode)                                                                                \
  X(WhenExprNode)                                                                                  \
  X(WhenStmtNode)                                                                                  \
  X(StaticExprNode)                                                                                \
  X(StaticStmtNode)                                                                                \
  X(OrExprNode)                                                                                    \
  X(AndExprNode)                                                                                   \
  X(BitwiseOrExprNode)                                                                             \
  X(BitwiseAndExprNode)                                                                            \
  X(BitwiseXorExprNode)                                                                            \
  X(EqualsExprNode)                                                                                \
  X(NotEqualsExprNode)                                                                             \
  X(GreaterEqualsExprNode)                                                                         \
  X(LessEqualsExprNode)                                                                            \
  X(GreaterExprNode)                                                                               \
  X(LessExprNode)                                                                                  \
  X(LeftShiftExprNode)                                                                             \
  X(RightShiftExprNode)                                                                            \
  X(AddExprNode)                                                                                   \
  X(SubtractExprNode)                                                                              \
  X(MultiplyExprNode)                                                                              \
  X(DivideExprNode)                                                                                \
  X(ModuloExprNode)                                                                                \
  X(RefExprNode)                                                                                   \
  X(AwaitExprNode)                                                                                 \
  X(NotExprNode)                                                                                   \
  X(BitwiseNotExprNode)                                                                            \
  X(DerefExprNode)                                                                                 \
  X(PositiveExprNode)                                                                              \
  X(NegateExprNode)                                                                                \
  X(EllipsisExprNode)                                                                              \
  X(DollarSignExprNode)                                                                            \
  X(FieldAccessExprNode)                                                                           \
  X(NumericFieldAccessExprNode)                                                                    \
  X(AsExprNode)                                                                                    \
  X(IsExprNode)                                                                                    \
  X(IndexingExprNode)                                                                              \
  X(IndexNode)                                                                                     \
  X(FunctionArgumentNode)                                                                          \
  X(FunctionCallExprNode)                                                                          \
  X(ScopeResolutionExprNode)                                                                       \
  X(PreIncrementStmtNode)                                                                          \
  X(PostIncrementStmtNode)                                                                         \
  X(PreDecrementStmtNode)                                                                          \
  X(PostDecrementStmtNode)                                                                         \
  X(ThrowStmtNode)                                                                                 \
  X(OperatorIdentAddNode)                                                                          \
  X(OperatorIdentSubNode)                                                                          \
  X(OperatorIdentStarNode)                                                                         \
  X(OperatorIdentDivNode)                                                                          \
  X(OperatorIdentModNode)                                                                          \
  X(OperatorIdentIncNode)                                                                          \
  X(OperatorIdentDecNode)                                                                          \
  X(OperatorIdentEqNode)                                                                           \
  X(OperatorIdentNeqNode)                                                                          \
  X(OperatorIdentGtNode)                                                                           \
  X(OperatorIdentLtNode)                                                                           \
  X(OperatorIdentGteNode)                                                                          \
  X(OperatorIdentLteNode)                                                                          \
  X(OperatorIdentNotNode)                                                                          \
  X(OperatorIdentAndNode)                                                                          \
  X(OperatorIdentOrNode)                                                                           \
  X(OperatorIdentBitwiseNotNode)                                                                   \
  X(OperatorIdentAmpersandNode)                                                                    \
  X(OperatorIdentBitwiseOrNode)                                                                    \
  X(OperatorIdentBitwiseXorNode)                                                                   \
  X(OperatorIdentLeftShiftNode)                                                                    \
  X(OperatorIdentRightShiftNode)                                                                   \
  X(OperatorIdentAssignNode)                                                                       \
  X(OperatorIdentAddAssignNode)                                                                    \
  X(OperatorIdentSubAssignNode)                                                                    \
  X(OperatorIdentMulAssignNode)                                                                    \
  X(OperatorIdentDivAssignNode)                                                                    \
  X(OperatorIdentModAssignNode)                                                                    \
  X(OperatorIdentBitwiseAndAssignNode)                                                             \
  X(OperatorIdentBitwiseOrAssignNode)                                                              \
  X(OperatorIdentBitwiseXorAssignNode)                                                             \
  X(OperatorIdentLeftShiftAssignNode)                                                              \
  X(OperatorIdentRightShiftAssignNode)                                                             \
  X(OperatorIdentIxNode)                                                                           \
  X(OperatorIdentFuncallNode)                                                                      \
  X(OperatorIdentIxAssignNode)                                                                     \
  X(OperatorIdentAsNode)                                                                           \
  X(OperatorFunctionDeclNode)                                                                      \
  X(OperatorIdentifierNode)                                                                        \
  X(AssignmentStmtNode)                                                                            \
  X(AddAssignStmtNode)                                                                             \
  X(SubAssignStmtNode)                                                                             \
  X(MulAssignStmtNode)                                                                             \
  X(DivAssignStmtNode)                                                                             \
  X(ModAssignStmtNode)                                                                             \
  X(LeftShiftAssignStmtNode)                                                                       \
  X(RightShiftAssignStmtNode)                                                                      \
  X(BitwiseAndAssignStmtNode)                                                                      \
  X(BitwiseOrAssignStmtNode)                                                                       \
  X(BitwiseXorAssignStmtNode)                                                                      \
  X(ForInStmtNode)                                                                                 \
  X(WhileStmtNode)                                                                                 \
  X(LabelStmtNode)                                                                                 \
  X(GotoStmtNode)                                                                                  \
  X(ContinueStmtNode)                                                                              \
  X(ReturnStmtNode)                                                                                \
  X(FunctionParameterNode)                                                                         \
  X(ImplicitParameterListNode)                                                                     \
  X(FunctionSignatureCaptureDesignatorNode)                                                        \
  X(FunctionSignatureCaptureDesignatorListNode)                                                    \
  X(FunctionSignatureNode)                                                                         \
  X(FunctionBodyNode)                                                                              \
  X(FunctionDeclNode)                                                                              \
  X(FunctionExprNode)                                                                              \
  X(LambdaExprNode)                                                                                \
  X(TypeDeclNode)                                                                                  \
  X(ClassStaticDeclNode)                                                                           \
  X(ClassConstDeclNode)                                                                            \
  X(ClassFieldNode)                                                                                \
  X(ClassDeclNode)                                                                                 \
  X(ConceptDeclNode)                                                                               \
  X(ClassHeaderDeclsNode)                                                                          \
  X(ClassBodyNode)                                                                                 \
  X(ClassHeaderFieldDeclNode)                                                                      \
  X(ClassHeaderConstDeclNode)                                                                      \
  X(BooleanLiteralNode)                                                                            \
  X(ThisLiteralNode)                                                                               \
  X(SuperLiteralNode)                                                                              \
  X(ThisTypeNode)                                                                                  \
  X(BaseTypeListNode)                                                                              \
  X(ClassConstructorNode)                                                                          \
  X(ClassDestructorNode)                                                                           \
  X(VisibilityNode)                                                                                \
  X(GenericParameterNode)                                                                          \
  X(GenericParameterListNode)                                                                      \
  X(TypeConstraintNode)                                                                            \
  X(ImplTypeExprNode)                                                                              \
  X(AnyTypeExprNode)                                                                               \
  X(ConstTypeExprNode)                                                                             \
  X(AsyncExprNode)                                                                                 \
  X(CopyExprNode)                                                                                  \
  X(MoveExprNode)                                                                                  \
  X(ClassBodyImplicitDeclNode)                                                                     \
  X(ImplicitDeclNode)                                                                              \
  X(OpenDeclNode)                                                                                  \
  X(OverrideDeclNode)                                                                              \
  X(DefaultDeclNode)                                                                               \
  X(DefaultLiteralNode)                                                                            \
  X(BuiltinTypeNode)                                                                               \
  X(BitIntTypeNode)                                                                                \
  X(ImportDeclNode)                                                                                \
  X(ImportItemNode)                                                                                \
  X(ImportItemWildcardNode)                                                                        \
  X(ImportHidingClauseNode)                                                                        \
  X(AsyncDeclNode)                                                                                 \
  X(RecordDeclNode)                                                                                \
  X(UnionDeclNode)                                                                                 \
  X(EnumDeclNode)                                                                                  \
  X(EnumVariantNode)                                                                               \
  X(BreakStmtNode)                                                                                 \
  X(AnnotationNode)                                                                                \
  X(TypeOfExprNode)                                                                                \
  X(QuestionMarkExprNode)                                                                          \
  X(ExclamationMarkExprNode)                                                                       \
  X(SealedDeclNode)                                                                                \
  X(MutDeclNode)                                                                                   \
  X(AbstractDeclNode)                                                                              \
  X(TypeFieldNode)

} // namespace amelia
